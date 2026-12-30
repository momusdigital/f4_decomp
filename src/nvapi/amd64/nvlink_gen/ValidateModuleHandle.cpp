#include "f4_common.h"
#include <windows.h>

enum _NVAPI_MODULE_ID { NVAPI_MODULE_DEFAULT = 0 };
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_ERROR = -1 };

extern unsigned char g_nvapi_moduleUnloadPending[];
extern HMODULE g_nvapi_HModule[];
_NvAPI_Status LoadModule(_NVAPI_MODULE_ID moduleId);

// src: PC_PDB_2019 0x142938300
_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId) {
    unsigned count = 0;
    while (g_nvapi_moduleUnloadPending[moduleId]) {
        Sleep(100);
        if (++count >= 10)
            return NVAPI_ERROR;
    }
    if (!g_nvapi_HModule[moduleId])
        return LoadModule(moduleId);
    return NVAPI_OK;
}
