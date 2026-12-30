// twin propagate: copied from matched 0x1429391e0 (imm-masked-identical body), references renamed positionally; constants substituted
// src: PC_PDB_2019 0x14293a150 (_NvAPI_Status NvAPI_3D_GetProperty(char* szProfileName, NV_3D_SETTING* p3dSetting))
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };

struct NvDisplayHandle__;
struct _NV_HDCP_INFO_V2;

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_19;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* start);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status NvAPI_3D_GetProperty(NvDisplayHandle__* szProfileName, _NV_HDCP_INFO_V2* p3dSetting)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(NvDisplayHandle__*, _NV_HDCP_INFO_V2*);

    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }
    if (nvapi_vtbl_19 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_19 = g_nvapi_lpNvAPI_gpuQueryInterface(0x8061A4B1);
    if (nvapi_vtbl_19 == 0) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(NvDisplayHandle__*, _NV_HDCP_INFO_V2*))nvapi_vtbl_19;
    callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x8061A4B1, &callStart);
    retCode = cast(szProfileName, p3dSetting);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x8061A4B1, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}

