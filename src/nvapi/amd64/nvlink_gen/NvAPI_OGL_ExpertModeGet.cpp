#include "f4_common.h"

enum _NvAPI_Status
{
    NVAPI_OK = 0
};

enum _NVAPI_MODULE_ID
{
    NVAPI_MODULE_GPU = 0
};

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

typedef unsigned __int64 (*QueryInterfaceFunction)(unsigned int);
typedef void (*EnterHook)(unsigned int, unsigned __int64*);
typedef void (*LeaveHook)(unsigned int, unsigned __int64, _NvAPI_Status);
typedef _NvAPI_Status (*ExpertModeGetFn)(void*, void*, void*, void*);

extern QueryInterfaceFunction g_nvapi_lpNvAPI_gpuQueryInterface;
extern EnterHook g_nvapi_callStart;
extern LeaveHook g_nvapi_callReturn;
extern int g_module_numApiInUse[];
extern unsigned __int64 nvapi_vtbl_16;

// src: PC_PDB_2019 0x142939cf0
extern "C" _NvAPI_Status NvAPI_OGL_ExpertModeGet(void* pExpertDetailLevel,
    void* pExpertReportMask, void* pExpertOutputMask, void* pExpertCallback)
{
    _NVAPI_MODULE_ID nvapiModuleId;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    ExpertModeGetFn cast;

    nvapiModuleId = NVAPI_MODULE_GPU;
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK)
    {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return retCode;
    }

    if (nvapi_vtbl_16 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_16 = g_nvapi_lpNvAPI_gpuQueryInterface(0x22ed9516u);
    if (nvapi_vtbl_16 == 0)
    {
        g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
        return (_NvAPI_Status)-3;
    }

    cast = (ExpertModeGetFn)nvapi_vtbl_16;
    callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x22ed9516u, &callStart);
    retCode = cast(pExpertDetailLevel, pExpertReportMask, pExpertOutputMask, pExpertCallback);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x22ed9516u, callStart, retCode);
    g_module_numApiInUse[nvapiModuleId] = g_module_numApiInUse[nvapiModuleId] - 1;
    return retCode;
}
