#include "f4_common.h"
#include "enums/_NvAPI_Status.h"

extern int32_t g_module_numApiInUse[];

typedef int (*ModuleInvoke)(int moduleId, void* argument, void* userData);
typedef ModuleInvoke (*ModuleLookup)(int key);
typedef void (*ContextBegin)(int key, void** context);
typedef void (*ContextEnd)(int key, void* context, int result);

extern ModuleLookup g_nvapi_lpNvAPI_gpuQueryInterface;
extern ContextBegin g_nvapi_callStart;
extern ContextEnd g_nvapi_callReturn;
extern ModuleInvoke nvapi_vtbl_251;

int ValidateModuleHandle(int moduleId);

int NvAPI_GPU_SetupClusterTopology(unsigned long rootDisplayId, void* pClusterTopology, void* clusterId)
{
    struct __declspec(align(16)) CallFrame
    {
        ModuleInvoke cast;
        void* callStart;
        int retCode;
        int nvapiModuleId;
    };

    CallFrame frame;
    frame.nvapiModuleId = 0;
    ++g_module_numApiInUse[frame.nvapiModuleId];
    frame.retCode = ValidateModuleHandle(frame.nvapiModuleId);
    if (frame.retCode != 0)
    {
        --g_module_numApiInUse[frame.nvapiModuleId];
        return frame.retCode;
    }

    if (nvapi_vtbl_251 == 0 && g_nvapi_lpNvAPI_gpuQueryInterface != 0)
        nvapi_vtbl_251 = g_nvapi_lpNvAPI_gpuQueryInterface(0x8534b728);

    if (nvapi_vtbl_251 == 0)
    {
        --g_module_numApiInUse[frame.nvapiModuleId];
        return NVAPI_NO_IMPLEMENTATION;
    }

    frame.cast = nvapi_vtbl_251;
    frame.callStart = 0;
    if (g_nvapi_callStart != 0)
        g_nvapi_callStart(0x8534b728, &frame.callStart);

    frame.retCode = frame.cast(rootDisplayId, pClusterTopology, clusterId);
    if (g_nvapi_callReturn != 0)
        g_nvapi_callReturn(0x8534b728, frame.callStart, frame.retCode);

    --g_module_numApiInUse[frame.nvapiModuleId];
    return frame.retCode;
}
