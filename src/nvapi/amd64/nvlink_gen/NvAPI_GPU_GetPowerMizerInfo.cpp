#include "f4_common.h"
#include "enums/_NVAPI_MODULE_ID.h"
#include "enums/_NvAPI_Status.h"

typedef int (*NvFunc)(uint64_t, uint32_t, uint32_t, uint64_t);

extern int g_module_numApiInUse[];
extern NvFunc nvapi_vtbl_164;
extern NvFunc (*g_nvapi_lpNvAPI_gpuQueryInterface)(int);
extern void (*g_nvapi_callStart)(int, uint64_t*);
extern void (*g_nvapi_callReturn)(int, uint64_t, int);

int ValidateModuleHandle(int);

int NvAPI_GPU_GetPowerMizerInfo(uint64_t hPhysicalGpu, uint32_t powerSourceInfo, uint32_t select, uint64_t pLevelInfo)
{
    int nvapiModuleId = NVAPI_MODULE_GPU;
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    int retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }
    if (nvapi_vtbl_164 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0) {
        nvapi_vtbl_164 = g_nvapi_lpNvAPI_gpuQueryInterface(0x76bfa16b);
    }
    if (nvapi_vtbl_164 == 0) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    NvFunc cast = nvapi_vtbl_164;
    uint64_t callStart = 0;
    if (g_nvapi_callStart != 0) {
        g_nvapi_callStart(0x76bfa16b, &callStart);
    }
    retCode = cast(hPhysicalGpu, powerSourceInfo, select, pLevelInfo);
    if (g_nvapi_callReturn != 0) {
        g_nvapi_callReturn(0x76bfa16b, callStart, retCode);
    }
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
