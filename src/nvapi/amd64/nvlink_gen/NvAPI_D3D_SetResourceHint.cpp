// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum _NVAPI_D3D_SETRESOURCEHINT_CATEGORY { };

struct IUnknown;
struct NVDX_ObjectHandle__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_309;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142953ac0
extern "C" _NvAPI_Status NvAPI_D3D_SetResourceHint(IUnknown* pDev, NVDX_ObjectHandle__* obj, _NVAPI_D3D_SETRESOURCEHINT_CATEGORY dwHintCategory, unsigned long dwHintName, unsigned long* pdwHintValue)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_309 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_309 = g_nvapi_lpNvAPI_gpuQueryInterface(0x6C0ED98C);
    if (nvapi_vtbl_309 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(IUnknown*, NVDX_ObjectHandle__*, _NVAPI_D3D_SETRESOURCEHINT_CATEGORY, unsigned long, unsigned long*) = (_NvAPI_Status (*)(IUnknown*, NVDX_ObjectHandle__*, _NVAPI_D3D_SETRESOURCEHINT_CATEGORY, unsigned long, unsigned long*))nvapi_vtbl_309;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x6C0ED98C, &callStart);
    retCode = cast(pDev, obj, dwHintCategory, dwHintName, pdwHintValue);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x6C0ED98C, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
