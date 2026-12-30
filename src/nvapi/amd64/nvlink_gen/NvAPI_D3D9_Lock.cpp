// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct NVDX_ObjectHandle__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_365;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x1429589f0
extern "C" _NvAPI_Status NvAPI_D3D9_Lock(unsigned long* pDev, NVDX_ObjectHandle__* obj, unsigned long dwLockFlags, void** ppAddress, unsigned long* pPitch)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_365 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_365 = g_nvapi_lpNvAPI_gpuQueryInterface(0x6317345C);
    if (nvapi_vtbl_365 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, NVDX_ObjectHandle__*, unsigned long, void**, unsigned long*) = (_NvAPI_Status (*)(unsigned long*, NVDX_ObjectHandle__*, unsigned long, void**, unsigned long*))nvapi_vtbl_365;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x6317345C, &callStart);
    retCode = cast(pDev, obj, dwLockFlags, ppAddress, pPitch);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x6317345C, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
