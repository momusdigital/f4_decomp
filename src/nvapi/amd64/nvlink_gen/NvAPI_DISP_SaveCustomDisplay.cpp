#include "f4_common.h"

typedef unsigned long NvU32;
enum _NVAPI_MODULE_ID { NVAPI_MODULE_DEFAULT = 0 };
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);
extern "C" int g_module_numApiInUse[];
extern "C" void* nvapi_vtbl_223;
extern "C" void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(NvU32);
extern "C" void (*g_nvapi_callStart)(NvU32, uint64_t*);
extern "C" void (*g_nvapi_callReturn)(NvU32, uint64_t, _NvAPI_Status);

// src: PC_PDB_2019 0x14294c050
extern "C" _NvAPI_Status NvAPI_DISP_SaveCustomDisplay(NvU32 *pDisplayIds, NvU32 count, NvU32 isThisOutputIdOnly, NvU32 isThisMonitorIdOnly) {
    typedef _NvAPI_Status (*Entry)(NvU32 *pDisplayIds, NvU32 count, NvU32 isThisOutputIdOnly, NvU32 isThisMonitorIdOnly);
    enum { interfaceId = 0x49882876 };
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_DEFAULT;
    ++g_module_numApiInUse[nvapiModuleId];
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        --g_module_numApiInUse[nvapiModuleId];
        return retCode;
    }
    if (!nvapi_vtbl_223 && g_nvapi_lpNvAPI_gpuQueryInterface)
        nvapi_vtbl_223 = g_nvapi_lpNvAPI_gpuQueryInterface(interfaceId);
    if (!nvapi_vtbl_223) {
        --g_module_numApiInUse[nvapiModuleId];
        return NVAPI_NO_IMPLEMENTATION;
    }
    Entry cast = reinterpret_cast<Entry>(nvapi_vtbl_223);
    uint64_t callStart = 0;
    if (g_nvapi_callStart)
        g_nvapi_callStart(interfaceId, &callStart);
    retCode = cast(pDisplayIds, count, isThisOutputIdOnly, isThisMonitorIdOnly);
    if (g_nvapi_callReturn)
        g_nvapi_callReturn(interfaceId, callStart, retCode);
    --g_module_numApiInUse[nvapiModuleId];
    return retCode;
}
