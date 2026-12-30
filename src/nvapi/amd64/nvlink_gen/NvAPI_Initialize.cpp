#include "f4_common.h"
#include <windows.h>

enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_ERROR = -1 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_DEFAULT = 0 };
void InitCriticalSection();
_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);
extern CRITICAL_SECTION g_Lock;
extern int g_module_numApiInUse;
extern int g_module_RefCount;

// src: PC_PDB_2019 0x142938380
extern "C" _NvAPI_Status NvAPI_Initialize() {
    InitCriticalSection();
    EnterCriticalSection(&g_Lock);
    ++g_module_numApiInUse;
    int prevRefCount = g_module_RefCount;
    _NvAPI_Status status = ValidateModuleHandle(NVAPI_MODULE_DEFAULT);
    if (status == NVAPI_OK)
        g_module_RefCount = prevRefCount + 1;
    --g_module_numApiInUse;
    LeaveCriticalSection(&g_Lock);
    return status;
}
