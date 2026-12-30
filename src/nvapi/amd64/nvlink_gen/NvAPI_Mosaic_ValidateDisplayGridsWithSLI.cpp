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
extern void* nvapi_vtbl_284;
extern void* g_nvapi_lpNvAPI_gpuQueryInterface;
extern void* g_nvapi_callStart;
extern void* g_nvapi_callReturn;

_NvAPI_Status NvAPI_Mosaic_ValidateDisplayGridsWithSLI(void* pGpuTopologies, void* pGridTopologies, void* pTopoStatus, unsigned long gridCount)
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

    if (nvapi_vtbl_284 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_284 = ((void* (*)(uint32_t))g_nvapi_lpNvAPI_gpuQueryInterface)(0x1ecfd263u);

    if (nvapi_vtbl_284 == 0)
    {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return (_NvAPI_Status)-3;
    }

    cast = nvapi_vtbl_284;
    callStart = 0;
    if (g_nvapi_callStart != 0)
        ((void (*)(uint32_t, void**))g_nvapi_callStart)(0x1ecfd263u, &callStart);

    retCode = ((_NvAPI_Status (*)(void*, void*, void*, uint32_t))cast)(pGpuTopologies, pGridTopologies, pTopoStatus, gridCount);

    if (g_nvapi_callReturn != 0)
        ((void (*)(uint32_t, void*, _NvAPI_Status))g_nvapi_callReturn)(0x1ecfd263u, callStart, retCode);

    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
