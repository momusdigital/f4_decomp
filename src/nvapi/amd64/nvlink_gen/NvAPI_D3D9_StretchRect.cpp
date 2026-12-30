// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct NVDX_ObjectHandle__;
struct tagRECT;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_376;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142959960
extern "C" _NvAPI_Status NvAPI_D3D9_StretchRect(unsigned long* pDev, NVDX_ObjectHandle__* hSrcObj, const tagRECT* pSourceRect, NVDX_ObjectHandle__* hDstObj, const tagRECT* pDestRect, unsigned long Filter)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_376 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_376 = g_nvapi_lpNvAPI_gpuQueryInterface(0xAEAECD41);
    if (nvapi_vtbl_376 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, NVDX_ObjectHandle__*, const tagRECT*, NVDX_ObjectHandle__*, const tagRECT*, unsigned long) = (_NvAPI_Status (*)(unsigned long*, NVDX_ObjectHandle__*, const tagRECT*, NVDX_ObjectHandle__*, const tagRECT*, unsigned long))nvapi_vtbl_376;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0xAEAECD41, &callStart);
    retCode = cast(pDev, hSrcObj, pSourceRect, hDstObj, pDestRect, Filter);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0xAEAECD41, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
