// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum _NV_ENUM_DIRECTMODE_DISPLAY_FLAG { };

struct _NV_DIRECT_MODE_DISPLAY_HANDLE;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_266;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14294fd00
extern "C" _NvAPI_Status NvAPI_DISP_EnumerateDirectModeDisplays(unsigned long vendorId, unsigned long* pNumDisplays, _NV_DIRECT_MODE_DISPLAY_HANDLE* phDisplay, _NV_ENUM_DIRECTMODE_DISPLAY_FLAG flag)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_266 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_266 = g_nvapi_lpNvAPI_gpuQueryInterface(0x602F60D8);
    if (nvapi_vtbl_266 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long, unsigned long*, _NV_DIRECT_MODE_DISPLAY_HANDLE*, _NV_ENUM_DIRECTMODE_DISPLAY_FLAG) = (_NvAPI_Status (*)(unsigned long, unsigned long*, _NV_DIRECT_MODE_DISPLAY_HANDLE*, _NV_ENUM_DIRECTMODE_DISPLAY_FLAG))nvapi_vtbl_266;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x602F60D8, &callStart);
    retCode = cast(vendorId, pNumDisplays, phDisplay, flag);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x602F60D8, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
