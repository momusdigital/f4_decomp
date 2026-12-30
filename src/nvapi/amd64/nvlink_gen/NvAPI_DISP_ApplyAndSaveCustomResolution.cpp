#include "f4_common.h"
#include "enums/_NvAPI_Status.h"

typedef void* (*FactoryFn)(int id);
typedef void (*InitFn)(int id, void** context);
typedef void (*CleanupFn)(int id, void* context, int status);
typedef int (*DispatchFn)(int arg1, void* arg2);

extern int32_t g_module_numApiInUse[];
extern FactoryFn g_nvapi_lpNvAPI_gpuQueryInterface;
extern InitFn g_nvapi_callStart;
extern CleanupFn g_nvapi_callReturn;
extern DispatchFn nvapi_vtbl_262;

int ValidateModuleHandle(int moduleId);

struct __declspec(align(16)) CallFrame
{
    DispatchFn cast;
    void* callStart;
    int retCode;
    int nvapiModuleId;
};

int NvAPI_DISP_ApplyAndSaveCustomResolution(unsigned long displayId, void* pResolution)
{
    CallFrame frame;
    frame.nvapiModuleId = 0;

    g_module_numApiInUse[frame.nvapiModuleId] =
        g_module_numApiInUse[frame.nvapiModuleId] + 1;

    frame.retCode = ValidateModuleHandle(frame.nvapiModuleId);
    if (frame.retCode != 0) {
        g_module_numApiInUse[frame.nvapiModuleId] =
            g_module_numApiInUse[frame.nvapiModuleId] - 1;
        return frame.retCode;
    }

    if (nvapi_vtbl_262 == 0) {
        if (g_nvapi_lpNvAPI_gpuQueryInterface != 0)
            nvapi_vtbl_262 = (DispatchFn)g_nvapi_lpNvAPI_gpuQueryInterface(0x40bc7ee3);
    }

    if (nvapi_vtbl_262 == 0) {
        g_module_numApiInUse[frame.nvapiModuleId] =
            g_module_numApiInUse[frame.nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }

    frame.cast = nvapi_vtbl_262;
    frame.callStart = 0;

    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x40bc7ee3, &frame.callStart);

    frame.retCode = frame.cast(displayId, pResolution);

    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x40bc7ee3, frame.callStart, frame.retCode);

    g_module_numApiInUse[frame.nvapiModuleId] =
        g_module_numApiInUse[frame.nvapiModuleId] - 1;
    return frame.retCode;
}
