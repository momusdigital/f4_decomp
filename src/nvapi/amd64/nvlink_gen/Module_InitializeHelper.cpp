// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.
#include <string.h>

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct HINSTANCE__;

extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE__* module, const char* procName);

extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void* (*g_nvapi_lpNvAPI_pepQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);
extern void* nvapi_vtbl[];

// src: PC_PDB_2019 0x1429380c0
_NvAPI_Status Module_InitializeHelper(HINSTANCE__* hMod, _NVAPI_MODULE_ID moduleId)
{
    if (moduleId == 0)
    {
        _NvAPI_Status (*initInterface)() = 0;
        _NvAPI_Status status;
        g_nvapi_lpNvAPI_gpuQueryInterface = (void* (*)(unsigned int))GetProcAddress(hMod, "nvapi_QueryInterface");
        if (g_nvapi_lpNvAPI_gpuQueryInterface == 0)
            return (_NvAPI_Status)-1;
        initInterface = (_NvAPI_Status (*)())g_nvapi_lpNvAPI_gpuQueryInterface(0x150E828);
        if (initInterface == 0)
        {
            g_nvapi_lpNvAPI_gpuQueryInterface = 0;
            return (_NvAPI_Status)-1;
        }
        status = initInterface();
        if (status != 0)
        {
            g_nvapi_lpNvAPI_gpuQueryInterface = 0;
            return status;
        }
        g_nvapi_callStart = (void (*)(unsigned int, unsigned __int64*))g_nvapi_lpNvAPI_gpuQueryInterface(0x33C7358C);
        g_nvapi_callReturn = (void (*)(unsigned int, unsigned __int64, _NvAPI_Status))g_nvapi_lpNvAPI_gpuQueryInterface(0x593E8644);
        if (g_nvapi_callStart == 0 || g_nvapi_callReturn != 0)
        {
            g_nvapi_callStart = 0;
            g_nvapi_callReturn = 0;
        }
    }
    else if (moduleId == 1)
    {
        g_nvapi_lpNvAPI_pepQueryInterface = (void* (*)(unsigned int))GetProcAddress(hMod, "nvapi_pepQueryInterface");
        if (g_nvapi_lpNvAPI_pepQueryInterface == 0)
            return (_NvAPI_Status)-1;
    }
    memset(nvapi_vtbl, 0, 0x1200);
    return (_NvAPI_Status)0;
}
