// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum NVAPI_DEVICE_FEATURE_LEVEL { };

struct HINSTANCE__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_389;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14295ac60
extern "C" _NvAPI_Status NvAPI_D3D10_CreateDeviceAndSwapChain(unsigned long* pAdapter, unsigned long DriverType, HINSTANCE__* Software, unsigned int Flags, unsigned long HardwareLevel, unsigned int SDKVersion, unsigned long* pSwapChainDesc, unsigned long** ppSwapChain, unsigned long** ppDevice, NVAPI_DEVICE_FEATURE_LEVEL* pLevel)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_389 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_389 = g_nvapi_lpNvAPI_gpuQueryInterface(0x5B803DAF);
    if (nvapi_vtbl_389 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, unsigned long, HINSTANCE__*, unsigned int, unsigned long, unsigned int, unsigned long*, unsigned long**, unsigned long**, NVAPI_DEVICE_FEATURE_LEVEL*) = (_NvAPI_Status (*)(unsigned long*, unsigned long, HINSTANCE__*, unsigned int, unsigned long, unsigned int, unsigned long*, unsigned long**, unsigned long**, NVAPI_DEVICE_FEATURE_LEVEL*))nvapi_vtbl_389;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x5B803DAF, &callStart);
    retCode = cast(pAdapter, DriverType, Software, Flags, HardwareLevel, SDKVersion, pSwapChainDesc, ppSwapChain, ppDevice, pLevel);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x5B803DAF, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
