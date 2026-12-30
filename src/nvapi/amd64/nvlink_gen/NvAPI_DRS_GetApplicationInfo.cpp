#include "f4_common.h"

struct NVDRS_APPLICATION;
typedef unsigned short NvAPI_UnicodeString[2048];
struct NvDRSProfileHandle__;
typedef NvDRSProfileHandle__* NvDRSProfileHandle;
struct NvDRSSessionHandle__;
typedef NvDRSSessionHandle__* NvDRSSessionHandle;
typedef unsigned int NvU32;
enum _NVAPI_MODULE_ID { NVAPI_MODULE_DEFAULT = 0 };
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);
extern "C" int g_module_numApiInUse[];
extern "C" void* nvapi_vtbl_549;
extern "C" void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(NvU32);
extern "C" void (*g_nvapi_callStart)(NvU32, uint64_t*);
extern "C" void (*g_nvapi_callReturn)(NvU32, uint64_t, _NvAPI_Status);

// src: PC_PDB_2019 0x142969040
extern "C" _NvAPI_Status NvAPI_DRS_GetApplicationInfo(NvDRSSessionHandle hSession, NvDRSProfileHandle hProfile, NvAPI_UnicodeString appName, NVDRS_APPLICATION *pApplication) {
    typedef _NvAPI_Status (*Entry)(NvDRSSessionHandle hSession, NvDRSProfileHandle hProfile, NvAPI_UnicodeString appName, NVDRS_APPLICATION *pApplication);
    enum { interfaceId = 0xed1f8c69 };
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_DEFAULT;
    ++g_module_numApiInUse[nvapiModuleId];
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        --g_module_numApiInUse[nvapiModuleId];
        return retCode;
    }
    if (!nvapi_vtbl_549 && g_nvapi_lpNvAPI_gpuQueryInterface)
        nvapi_vtbl_549 = g_nvapi_lpNvAPI_gpuQueryInterface(interfaceId);
    if (!nvapi_vtbl_549) {
        --g_module_numApiInUse[nvapiModuleId];
        return NVAPI_NO_IMPLEMENTATION;
    }
    Entry cast = reinterpret_cast<Entry>(nvapi_vtbl_549);
    uint64_t callStart = 0;
    if (g_nvapi_callStart)
        g_nvapi_callStart(interfaceId, &callStart);
    retCode = cast(hSession, hProfile, appName, pApplication);
    if (g_nvapi_callReturn)
        g_nvapi_callReturn(interfaceId, callStart, retCode);
    --g_module_numApiInUse[nvapiModuleId];
    return retCode;
}
