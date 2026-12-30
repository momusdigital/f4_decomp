// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct tagRECT;
struct HWND__;
struct _RGNDATA;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_402;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14295c070
extern "C" _NvAPI_Status NvAPI_D3D9_Present(unsigned long* pDevice, unsigned long* pSwapChain, const tagRECT* pSourceRect, const tagRECT* pDestRect, HWND__* hDestWindowOverride, const _RGNDATA* pDirtyRegion)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_402 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_402 = g_nvapi_lpNvAPI_gpuQueryInterface(0x5650BEB);
    if (nvapi_vtbl_402 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, unsigned long*, const tagRECT*, const tagRECT*, HWND__*, const _RGNDATA*) = (_NvAPI_Status (*)(unsigned long*, unsigned long*, const tagRECT*, const tagRECT*, HWND__*, const _RGNDATA*))nvapi_vtbl_402;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x5650BEB, &callStart);
    retCode = cast(pDevice, pSwapChain, pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x5650BEB, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
