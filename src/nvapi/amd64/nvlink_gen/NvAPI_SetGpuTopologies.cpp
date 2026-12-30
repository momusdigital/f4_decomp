#include "f4_common.h"

enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_API_NOT_INITIALIZED = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_DEFAULT = 0 };

extern "C" int g_module_numApiInUse[];
extern "C" void* nvapi_vtbl_111;
extern "C" void* g_nvapi_lpNvAPI_gpuQueryInterface;
extern "C" void* g_nvapi_callStart;
extern "C" void* g_nvapi_callReturn;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

int NvAPI_SetGpuTopologies(void* pTopology, unsigned long flags)
{
    void* cast;
    uint64_t callStart;
    int retCode;
    int nvapiModuleId;

    nvapiModuleId = 0;
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    retCode = (int)ValidateModuleHandle((_NVAPI_MODULE_ID)nvapiModuleId);
    if (retCode != NVAPI_OK) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }
    if (nvapi_vtbl_111 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0) {
        nvapi_vtbl_111 = ((void* (*)(int))g_nvapi_lpNvAPI_gpuQueryInterface)(0x25201f3d);
    }
    if (nvapi_vtbl_111 == 0) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return NVAPI_API_NOT_INITIALIZED;
    }
    cast = nvapi_vtbl_111;
    callStart = 0;
    if (g_nvapi_callStart != 0) {
        ((void (*)(int, void*))g_nvapi_callStart)(0x25201f3d, &callStart);
    }
    retCode = ((int (*)(void*, int))cast)(pTopology, flags);
    if (g_nvapi_callReturn != 0) {
        ((void (*)(int, uint64_t, int))g_nvapi_callReturn)(0x25201f3d, callStart, retCode);
    }
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
