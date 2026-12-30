// src: PC_PDB_2019 0x14295cc00 (names and layout from the PDB facts)
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };

struct IUnknown;

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_410;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* start);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status NvAPI_D3D1x_Present(IUnknown* pDevice, unsigned long* pSwapChain, unsigned int SyncInterval, unsigned int Flags)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(IUnknown*, unsigned long*, unsigned int, unsigned int);

    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }
    if (nvapi_vtbl_410 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_410 = g_nvapi_lpNvAPI_gpuQueryInterface(0x3b845a1);
    if (nvapi_vtbl_410 == 0) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(IUnknown*, unsigned long*, unsigned int, unsigned int))nvapi_vtbl_410;
    callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x3b845a1, &callStart);
    retCode = cast(pDevice, pSwapChain, SyncInterval, Flags);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x3b845a1, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
