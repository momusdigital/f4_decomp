// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct _NV_MOSAIC_GRID_TOPO_V2;
struct _NV_RECT;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_282;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x1429513c0
extern "C" _NvAPI_Status NvAPI_Mosaic_GetMosaicViewports(_NV_MOSAIC_GRID_TOPO_V2* pGridTopology, unsigned long baseWidth, unsigned long baseHeight, unsigned char bezelCorrected, unsigned long* totalWidth, unsigned long* totalHeight, _NV_RECT* viewports)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_282 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_282 = g_nvapi_lpNvAPI_gpuQueryInterface(0x7EBA036);
    if (nvapi_vtbl_282 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(_NV_MOSAIC_GRID_TOPO_V2*, unsigned long, unsigned long, unsigned char, unsigned long*, unsigned long*, _NV_RECT*) = (_NvAPI_Status (*)(_NV_MOSAIC_GRID_TOPO_V2*, unsigned long, unsigned long, unsigned char, unsigned long*, unsigned long*, _NV_RECT*))nvapi_vtbl_282;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x7EBA036, &callStart);
    retCode = cast(pGridTopology, baseWidth, baseHeight, bezelCorrected, totalWidth, totalHeight, viewports);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x7EBA036, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
