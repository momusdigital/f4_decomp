// twin propagate: copied from matched 0x142938ab0 (imm-masked-identical body), references renamed positionally; constants substituted
// src: PC_PDB_2019 0x14294a1a0 (_NvAPI_Status NvAPI_GetImageSharpeningInfo(NvDisplayHandle__* hNvDisplay, unsigned long outputId, NV_DISPLAY_IMAGE_SHARPENING_INFO* pImageSharpeningInfo))
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };

struct NvPhysicalGpuHandle__;
struct _NV_GPU_CONNECTOR_INFO_V1;

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_202;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* start);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status NvAPI_GetImageSharpeningInfo(NvPhysicalGpuHandle__* hNvDisplay, unsigned long outputId, _NV_GPU_CONNECTOR_INFO_V1* pImageSharpeningInfo)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(NvPhysicalGpuHandle__*, unsigned long, _NV_GPU_CONNECTOR_INFO_V1*);

    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }
    if (nvapi_vtbl_202 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_202 = g_nvapi_lpNvAPI_gpuQueryInterface(0x9FB063DF);
    if (nvapi_vtbl_202 == 0) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(NvPhysicalGpuHandle__*, unsigned long, _NV_GPU_CONNECTOR_INFO_V1*))nvapi_vtbl_202;
    callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x9FB063DF, &callStart);
    retCode = cast(hNvDisplay, outputId, pImageSharpeningInfo);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x9FB063DF, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
