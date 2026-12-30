// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_15;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142939b80
extern "C" _NvAPI_Status NvAPI_OGL_ExpertModeSet(unsigned long expertDetailLevel, unsigned long expertReportMask, unsigned long expertOutputMask, void (*expertCallback)(unsigned int, unsigned int, unsigned int, int, const char*))
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_15 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_15 = g_nvapi_lpNvAPI_gpuQueryInterface(0x3805EF7A);
    if (nvapi_vtbl_15 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long, unsigned long, unsigned long, void (*)(unsigned int, unsigned int, unsigned int, int, const char*)) = (_NvAPI_Status (*)(unsigned long, unsigned long, unsigned long, void (*)(unsigned int, unsigned int, unsigned int, int, const char*)))nvapi_vtbl_15;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x3805EF7A, &callStart);
    retCode = cast(expertDetailLevel, expertReportMask, expertOutputMask, expertCallback);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x3805EF7A, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
