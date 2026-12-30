// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

// src: PDB 1.10.155 (member layout)
struct NV_HYBRID_APP_INFO
{
    unsigned long version;
    char appName[256];
    char friendlyName[256];
};

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_247;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14294e260
extern "C" _NvAPI_Status NvAPI_Hybrid_IsAppMigrationStateChangeable(NV_HYBRID_APP_INFO app, unsigned long* allowed)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_247 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_247 = g_nvapi_lpNvAPI_gpuQueryInterface(0x584CB0B6);
    if (nvapi_vtbl_247 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(NV_HYBRID_APP_INFO, unsigned long*) = (_NvAPI_Status (*)(NV_HYBRID_APP_INFO, unsigned long*))nvapi_vtbl_247;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x584CB0B6, &callStart);
    retCode = cast(app, allowed);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x584CB0B6, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
