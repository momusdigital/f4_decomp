#include "f4_common.h"

enum NVAPI_MODULE_ID : int32_t
{
    NVAPI_MODULE_DEFAULT = 0
};

enum _NvAPI_Status : int32_t
{
    NVAPI_OK = 0
};

_NvAPI_Status ValidateModuleHandle(NVAPI_MODULE_ID moduleId);

extern int32_t g_module_numApiInUse[];
extern void* nvapi_vtbl_516;
extern void* g_nvapi_lpNvAPI_gpuQueryInterface;
extern void* g_nvapi_callStart;
extern void* g_nvapi_callReturn;

_NvAPI_Status NvAPI_D3D9_CreateSwapChain(void* hStereoHandle, void* pPresentationParameters, void* ppSwapChain, uint32_t mode)
{
    NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_DEFAULT;
    _NvAPI_Status retCode;
    void* callStart;
    void* cast;

    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK)
    {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }

    if (nvapi_vtbl_516 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_516 = ((void* (*)(uint32_t))g_nvapi_lpNvAPI_gpuQueryInterface)(0x1a131e09u);

    if (nvapi_vtbl_516 == 0)
    {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return (_NvAPI_Status)-3;
    }

    cast = nvapi_vtbl_516;
    callStart = 0;
    if (g_nvapi_callStart != 0)
        ((void (*)(uint32_t, void**))g_nvapi_callStart)(0x1a131e09u, &callStart);

    retCode = ((_NvAPI_Status (*)(void*, void*, void*, uint32_t))cast)(hStereoHandle, pPresentationParameters, ppSwapChain, mode);

    if (g_nvapi_callReturn != 0)
        ((void (*)(uint32_t, void*, _NvAPI_Status))g_nvapi_callReturn)(0x1a131e09u, callStart, retCode);

    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
