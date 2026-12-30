#include "f4_common.h"
#include "enums/_NVAPI_MODULE_ID.h"
#include "enums/_NvAPI_Status.h"

typedef int (*NvFunc)(uint64_t, uint32_t, uint32_t, uint64_t);

extern int g_module_numApiInUse[];
extern NvFunc nvapi_vtbl_189;
extern NvFunc (*g_nvapi_lpNvAPI_gpuQueryInterface)(int);
extern void (*g_nvapi_callStart)(int, uint64_t*);
extern void (*g_nvapi_callReturn)(int, uint64_t, int);

int ValidateModuleHandle(int);

int NvAPI_SetInfoFrame(uint64_t hNvDisplay, unsigned long displayId, uint32_t type, uint64_t pInfoFrame)
{
    int nvapiModuleId = NVAPI_MODULE_GPU;
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    int retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }
    if (nvapi_vtbl_189 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0) {
        nvapi_vtbl_189 = g_nvapi_lpNvAPI_gpuQueryInterface(0x69c6f365);
    }
    if (nvapi_vtbl_189 == 0) {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    NvFunc cast = nvapi_vtbl_189;
    uint64_t callStart = 0;
    if (g_nvapi_callStart != 0) {
        g_nvapi_callStart(0x69c6f365, &callStart);
    }
    retCode = cast(hNvDisplay, displayId, type, pInfoFrame);
    if (g_nvapi_callReturn != 0) {
        g_nvapi_callReturn(0x69c6f365, callStart, retCode);
    }
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
