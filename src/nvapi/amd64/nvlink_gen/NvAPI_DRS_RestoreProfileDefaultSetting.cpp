#include "f4_common.h"

enum _NVAPI_MODULE_ID
{
    NvapiDefaultModule = 0
};

enum _NvAPI_Status
{
    NVAPI_OK = 0,
    NVAPI_NO_IMPLEMENTATION = -3
};

typedef _NvAPI_Status (*DisplaySettingsFn)(uint64_t, uint64_t, uint32_t);

extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(uint32_t);
extern void (*g_nvapi_callStart)(uint32_t, uint64_t*);
extern void (*g_nvapi_callReturn)(uint32_t, uint64_t, _NvAPI_Status);
extern int32_t g_module_numApiInUse[];
extern DisplaySettingsFn nvapi_vtbl_562;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID);

_NvAPI_Status NvAPI_DRS_RestoreProfileDefaultSetting(uint64_t hSession, uint64_t hProfile, unsigned long settingId)
{
    DisplaySettingsFn cast;
    uint64_t callStart;
    _NvAPI_Status retCode;
    _NVAPI_MODULE_ID nvapiModuleId;

    nvapiModuleId = NvapiDefaultModule;
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK)
    {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }

    if (nvapi_vtbl_562 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_562 = reinterpret_cast<DisplaySettingsFn>(g_nvapi_lpNvAPI_gpuQueryInterface(0x53f0381eu));

    if (nvapi_vtbl_562 == 0)
    {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }

    cast = nvapi_vtbl_562;
    callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x53f0381eu, &callStart);

    retCode = cast(hSession, hProfile, settingId);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x53f0381eu, callStart, retCode);

    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
