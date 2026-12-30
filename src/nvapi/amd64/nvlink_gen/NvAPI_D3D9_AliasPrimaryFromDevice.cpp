// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct NVDX_ObjectHandle__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_363;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x1429586d0
extern "C" _NvAPI_Status NvAPI_D3D9_AliasPrimaryFromDevice(unsigned long* pDevTo, unsigned long* pDevFrom, unsigned long dwIndex, unsigned long** ppSurf, NVDX_ObjectHandle__** pHandle)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_363 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_363 = g_nvapi_lpNvAPI_gpuQueryInterface(0x7C20C5BE);
    if (nvapi_vtbl_363 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, unsigned long*, unsigned long, unsigned long**, NVDX_ObjectHandle__**) = (_NvAPI_Status (*)(unsigned long*, unsigned long*, unsigned long, unsigned long**, NVDX_ObjectHandle__**))nvapi_vtbl_363;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x7C20C5BE, &callStart);
    retCode = cast(pDevTo, pDevFrom, dwIndex, ppSurf, pHandle);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x7C20C5BE, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
