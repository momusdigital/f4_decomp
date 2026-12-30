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
extern DisplaySettingsFn nvapi_vtbl_235;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID);

_NvAPI_Status NvAPI_Disp_DpAuxChannelControl(uint64_t hNvDisplay, uint64_t pDpcdParams, unsigned long reserved)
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

    if (nvapi_vtbl_235 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_235 = reinterpret_cast<DisplaySettingsFn>(g_nvapi_lpNvAPI_gpuQueryInterface(0x8eb56969u));

    if (nvapi_vtbl_235 == 0)
    {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }

    cast = nvapi_vtbl_235;
    callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x8eb56969u, &callStart);

    retCode = cast(hNvDisplay, pDpcdParams, reserved);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x8eb56969u, callStart, retCode);

    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
