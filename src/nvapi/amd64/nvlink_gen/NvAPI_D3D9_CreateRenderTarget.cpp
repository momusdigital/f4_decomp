// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct NVDX_ObjectHandle__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_377;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142959af0
extern "C" _NvAPI_Status NvAPI_D3D9_CreateRenderTarget(unsigned long* pDev, unsigned int Width, unsigned int Height, unsigned long Format, unsigned long MultiSample, unsigned long MultisampleQuality, int Lockable, unsigned long** ppSurface, NVDX_ObjectHandle__** pHandle)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_377 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_377 = g_nvapi_lpNvAPI_gpuQueryInterface(0xB3827C8);
    if (nvapi_vtbl_377 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, unsigned int, unsigned int, unsigned long, unsigned long, unsigned long, int, unsigned long**, NVDX_ObjectHandle__**) = (_NvAPI_Status (*)(unsigned long*, unsigned int, unsigned int, unsigned long, unsigned long, unsigned long, int, unsigned long**, NVDX_ObjectHandle__**))nvapi_vtbl_377;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0xB3827C8, &callStart);
    retCode = cast(pDev, Width, Height, Format, MultiSample, MultisampleQuality, Lockable, ppSurface, pHandle);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0xB3827C8, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
