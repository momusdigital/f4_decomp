#include "f4_common.h"

enum _NvAPI_Status
{
    NVAPI_OK = 0,
    NVAPI_NO_IMPLEMENTATION = -3
};

enum _NVAPI_MODULE_ID
{
    NVAPI_MODULE_CORE = 0
};

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

typedef _NvAPI_Status (*GetErrorMessageFunc)(_NvAPI_Status nr, char* szDesc);
typedef GetErrorMessageFunc (*GetEntryFunc)(unsigned id);
typedef void (*CallStartFunc)(unsigned id, uint64_t* callStart);
typedef void (*CallEndFunc)(unsigned id, uint64_t callStart, _NvAPI_Status retCode);

extern "C" int g_module_numApiInUse[];
extern "C" GetErrorMessageFunc nvapi_vtbl;
extern "C" GetEntryFunc g_nvapi_lpNvAPI_gpuQueryInterface;
extern "C" CallStartFunc g_nvapi_callStart;
extern "C" CallEndFunc g_nvapi_callReturn;

// src: PC_PDB_2019 0x142938680
extern "C" _NvAPI_Status NvAPI_GetErrorMessage(_NvAPI_Status nr, char* szDesc)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_CORE;
    _NvAPI_Status retCode;
    uint64_t callStart;
    GetErrorMessageFunc cast;

    g_module_numApiInUse[nvapiModuleId] += 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK)
    {
        g_module_numApiInUse[nvapiModuleId] -= 1;
        return retCode;
    }

    if (!nvapi_vtbl)
    {
        if (g_nvapi_lpNvAPI_gpuQueryInterface)
            nvapi_vtbl = g_nvapi_lpNvAPI_gpuQueryInterface(0x6c2d048c);
    }

    if (!nvapi_vtbl)
    {
        g_module_numApiInUse[nvapiModuleId] -= 1;
        return NVAPI_NO_IMPLEMENTATION;
    }

    cast = nvapi_vtbl;
    callStart = 0;
    if (g_nvapi_callStart)
        g_nvapi_callStart(0x6c2d048c, &callStart);

    retCode = cast(nr, szDesc);

    if (g_nvapi_callReturn)
        g_nvapi_callReturn(0x6c2d048c, callStart, retCode);

    g_module_numApiInUse[nvapiModuleId] -= 1;
    return retCode;
}

