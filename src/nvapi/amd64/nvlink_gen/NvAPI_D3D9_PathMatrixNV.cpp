#include "f4_common.h"
#include "enums/_NVAPI_MODULE_ID.h"
#include "enums/_NvAPI_Status.h"

typedef int NvAPI_Status;
typedef int NVAPI_MODULE_ID;
typedef NvAPI_Status (*PathMatrixFn)(int, int, void*);

extern int g_module_numApiInUse[];
extern void* nvapi_vtbl_327;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int);
extern void (*g_nvapi_callStart)(unsigned int, unsigned long long*);
extern void (*g_nvapi_callReturn)(unsigned int, unsigned long long, int);
NvAPI_Status ValidateModuleHandle(NVAPI_MODULE_ID id);

// src: PC_PDB_2019 0x142955440
NvAPI_Status NvAPI_D3D9_PathMatrixNV(unsigned long context, int paramType, void* value)
{
    NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_GPU;
    g_module_numApiInUse[nvapiModuleId] += 1;
    NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        g_module_numApiInUse[nvapiModuleId] -= 1;
        return retCode;
    }
    if (nvapi_vtbl_327 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_327 = g_nvapi_lpNvAPI_gpuQueryInterface(0xd2f6c499);
    if (nvapi_vtbl_327 == 0) {
        g_module_numApiInUse[nvapiModuleId] -= 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    PathMatrixFn cast = (PathMatrixFn)nvapi_vtbl_327;
    unsigned long long callStart = 0;
    if (g_nvapi_callStart)
        g_nvapi_callStart(0xd2f6c499, &callStart);
    retCode = cast(context, paramType, value);
    if (g_nvapi_callReturn)
        g_nvapi_callReturn(0xd2f6c499, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId] -= 1;
    return retCode;
}
