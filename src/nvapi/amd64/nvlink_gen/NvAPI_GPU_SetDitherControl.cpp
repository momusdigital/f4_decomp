// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum _NVAPI_DITHER_TYPE { };
enum _NVAPI_DITHER_BITS { };
enum _NVAPI_DITHER_MODE { };

struct NvPhysicalGpuHandle__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_101;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x1429413e0
extern "C" _NvAPI_Status NvAPI_GPU_SetDitherControl(NvPhysicalGpuHandle__* hPhysicalGpu, unsigned long outputId, _NVAPI_DITHER_TYPE type, _NVAPI_DITHER_BITS bits, _NVAPI_DITHER_MODE mode)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    g_module_numApiInUse[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return retCode;
    }
    if (nvapi_vtbl_101 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_101 = g_nvapi_lpNvAPI_gpuQueryInterface(0xDF0DFCDD);
    if (nvapi_vtbl_101 == 0)
    {
        g_module_numApiInUse[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(NvPhysicalGpuHandle__*, unsigned long, _NVAPI_DITHER_TYPE, _NVAPI_DITHER_BITS, _NVAPI_DITHER_MODE) = (_NvAPI_Status (*)(NvPhysicalGpuHandle__*, unsigned long, _NVAPI_DITHER_TYPE, _NVAPI_DITHER_BITS, _NVAPI_DITHER_MODE))nvapi_vtbl_101;
    unsigned __int64 callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0xDF0DFCDD, &callStart);
    retCode = cast(hPhysicalGpu, outputId, type, bits, mode);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0xDF0DFCDD, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId]--;
    return retCode;
}
