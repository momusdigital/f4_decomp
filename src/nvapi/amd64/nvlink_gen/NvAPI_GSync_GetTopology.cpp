#include "f4_common.h"

struct NV_GSYNC_DISPLAY;
struct NV_GSYNC_GPU;
struct NvGSyncDeviceHandle__;
typedef NvGSyncDeviceHandle__* NvGSyncDeviceHandle;
typedef unsigned int NvU32;
enum _NVAPI_MODULE_ID { NVAPI_MODULE_DEFAULT = 0 };
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);
extern "C" int g_module_numApiInUse[];
extern "C" void* nvapi_vtbl_295;
extern "C" void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(NvU32);
extern "C" void (*g_nvapi_callStart)(NvU32, uint64_t*);
extern "C" void (*g_nvapi_callReturn)(NvU32, uint64_t, _NvAPI_Status);

// src: PC_PDB_2019 0x142952660
extern "C" _NvAPI_Status NvAPI_GSync_GetTopology(NvGSyncDeviceHandle hNvGSyncDevice, NvU32 *gsyncGpuCount, NV_GSYNC_GPU *gsyncGPUs, NvU32 *gsyncDisplayCount, NV_GSYNC_DISPLAY *gsyncDisplays) {
    typedef _NvAPI_Status (*Entry)(NvGSyncDeviceHandle hNvGSyncDevice, NvU32 *gsyncGpuCount, NV_GSYNC_GPU *gsyncGPUs, NvU32 *gsyncDisplayCount, NV_GSYNC_DISPLAY *gsyncDisplays);
    enum { interfaceId = 0x4562bc38 };
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_DEFAULT;
    ++g_module_numApiInUse[nvapiModuleId];
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        --g_module_numApiInUse[nvapiModuleId];
        return retCode;
    }
    if (!nvapi_vtbl_295 && g_nvapi_lpNvAPI_gpuQueryInterface)
        nvapi_vtbl_295 = g_nvapi_lpNvAPI_gpuQueryInterface(interfaceId);
    if (!nvapi_vtbl_295) {
        --g_module_numApiInUse[nvapiModuleId];
        return NVAPI_NO_IMPLEMENTATION;
    }
    Entry cast = reinterpret_cast<Entry>(nvapi_vtbl_295);
    uint64_t callStart = 0;
    if (g_nvapi_callStart)
        g_nvapi_callStart(interfaceId, &callStart);
    retCode = cast(hNvGSyncDevice, gsyncGpuCount, gsyncGPUs, gsyncDisplayCount, gsyncDisplays);
    if (g_nvapi_callReturn)
        g_nvapi_callReturn(interfaceId, callStart, retCode);
    --g_module_numApiInUse[nvapiModuleId];
    return retCode;
}
