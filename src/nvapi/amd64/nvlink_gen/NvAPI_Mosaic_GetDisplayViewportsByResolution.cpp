// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct _NV_RECT;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_281;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142951240
extern "C" _NvAPI_Status NvAPI_Mosaic_GetDisplayViewportsByResolution(unsigned long displayId, unsigned long srcWidth, unsigned long srcHeight, _NV_RECT* viewports, unsigned char* bezelCorrected)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_281 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_281 = g_nvapi_lpNvAPI_gpuQueryInterface(0xDC6DC8D3);
    if (nvapi_vtbl_281 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long, unsigned long, unsigned long, _NV_RECT*, unsigned char*) = (_NvAPI_Status (*)(unsigned long, unsigned long, unsigned long, _NV_RECT*, unsigned char*))nvapi_vtbl_281;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0xDC6DC8D3, &callStart);
    retCode = cast(displayId, srcWidth, srcHeight, viewports, bezelCorrected);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0xDC6DC8D3, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
