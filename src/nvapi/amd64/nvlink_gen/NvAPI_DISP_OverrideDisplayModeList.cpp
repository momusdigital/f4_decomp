// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct _NV_DISPLAY_MODE_INFO;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_195;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142949790
extern "C" _NvAPI_Status NvAPI_DISP_OverrideDisplayModeList(unsigned long displayId, unsigned long modeCount, _NV_DISPLAY_MODE_INFO* modeList, unsigned long enableOutput)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_195 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_195 = g_nvapi_lpNvAPI_gpuQueryInterface(0x291BFF2);
    if (nvapi_vtbl_195 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long, unsigned long, _NV_DISPLAY_MODE_INFO*, unsigned long) = (_NvAPI_Status (*)(unsigned long, unsigned long, _NV_DISPLAY_MODE_INFO*, unsigned long))nvapi_vtbl_195;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x291BFF2, &callStart);
    retCode = cast(displayId, modeCount, modeList, enableOutput);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x291BFF2, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
