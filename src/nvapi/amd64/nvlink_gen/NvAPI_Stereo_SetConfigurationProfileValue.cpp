// src: PC_PDB_2019 0x142961130 (names and layout from the PDB facts)
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };

enum _NV_StereoRegistryID { _NV_StereoRegistryID_zero = 0 };
enum _NV_StereoRegistryProfileType { _NV_StereoRegistryProfileType_zero = 0 };

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_459;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* start);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status NvAPI_Stereo_SetConfigurationProfileValue(_NV_StereoRegistryProfileType registryProfileType, _NV_StereoRegistryID valueRegistryID, void* pValue)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(_NV_StereoRegistryProfileType, _NV_StereoRegistryID, void*);

    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }
    if (nvapi_vtbl_459 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_459 = g_nvapi_lpNvAPI_gpuQueryInterface(0x24409f48);
    if (nvapi_vtbl_459 == 0) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(_NV_StereoRegistryProfileType, _NV_StereoRegistryID, void*))nvapi_vtbl_459;
    callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x24409f48, &callStart);
    retCode = cast(registryProfileType, valueRegistryID, pValue);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x24409f48, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
