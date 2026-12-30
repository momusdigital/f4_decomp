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
extern DispatchFn nvapi_vtbl_192;

int ValidateModuleHandle(int moduleId);

struct __declspec(align(16)) CallFrame
{
    DispatchFn cast;
    void* callStart;
    int retCode;
    int nvapiModuleId;
};

int NvAPI_Disp_InfoFrameControl(unsigned long displayId, void* pInfoframeData)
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

    if (nvapi_vtbl_192 == 0) {
        if (g_nvapi_lpNvAPI_gpuQueryInterface != 0)
            nvapi_vtbl_192 = (DispatchFn)g_nvapi_lpNvAPI_gpuQueryInterface(0x6067af3f);
    }

    if (nvapi_vtbl_192 == 0) {
        g_module_numApiInUse[frame.nvapiModuleId] =
            g_module_numApiInUse[frame.nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }

    frame.cast = nvapi_vtbl_192;
    frame.callStart = 0;

    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x6067af3f, &frame.callStart);

    frame.retCode = frame.cast(displayId, pInfoframeData);

    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x6067af3f, frame.callStart, frame.retCode);

    g_module_numApiInUse[frame.nvapiModuleId] =
        g_module_numApiInUse[frame.nvapiModuleId] - 1;
    return frame.retCode;
}
