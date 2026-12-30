// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.
#include <string.h>

enum _NvAPI_Status { };

struct HINSTANCE__;
struct _RTL_CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__* module);

void InitCriticalSection();
void DeInitCriticalSection();

extern _RTL_CRITICAL_SECTION g_Lock;
extern void* (*g_nvapi_lpNvAPI_gpuQueryInterface)(unsigned int id);
extern void (*g_nvapi_callStart)(unsigned int id, unsigned __int64* callStart);
extern void (*g_nvapi_callReturn)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);
extern HINSTANCE__* g_nvapi_HModule[];
extern bool g_nvapi_moduleUnloadPending[];
extern int g_module_numApiInUse[];
extern unsigned long g_module_RefCount[];
extern void* nvapi_vtbl[];

// src: PC_PDB_2019 0x142938400
extern "C" _NvAPI_Status NvAPI_Unload()
{
    InitCriticalSection();
    _NvAPI_Status (*nvapiUnload)() = 0;
    g_nvapi_moduleUnloadPending[0] = true;
    if (g_nvapi_HModule[0] == 0 || g_nvapi_lpNvAPI_gpuQueryInterface == 0)
    {
        g_nvapi_moduleUnloadPending[0] = false;
        return (_NvAPI_Status)-4;
    }
    if (g_module_numApiInUse[0] != 0)
    {
        g_nvapi_moduleUnloadPending[0] = false;
        return (_NvAPI_Status)-1;
    }
    EnterCriticalSection(&g_Lock);
    g_module_RefCount[0]--;
    if (g_module_RefCount[0] != 0)
    {
        g_nvapi_moduleUnloadPending[0] = false;
        LeaveCriticalSection(&g_Lock);
        return (_NvAPI_Status)0;
    }
    nvapiUnload = (_NvAPI_Status (*)())g_nvapi_lpNvAPI_gpuQueryInterface(0xD22BDD7E);
    if (nvapiUnload == 0)
    {
        g_nvapi_moduleUnloadPending[0] = false;
        LeaveCriticalSection(&g_Lock);
        return (_NvAPI_Status)-3;
    }
    if (nvapiUnload() != 0)
    {
        g_module_RefCount[0]++;
        g_nvapi_moduleUnloadPending[0] = false;
        LeaveCriticalSection(&g_Lock);
        return (_NvAPI_Status)-1;
    }
    g_nvapi_lpNvAPI_gpuQueryInterface = 0;
    FreeLibrary(g_nvapi_HModule[0]);
    g_nvapi_HModule[0] = 0;
    g_nvapi_callStart = 0;
    g_nvapi_callReturn = 0;
    g_module_numApiInUse[0] = 0;
    g_module_RefCount[0] = 0;
    memset(nvapi_vtbl, 0, 0x1200);
    g_nvapi_moduleUnloadPending[0] = false;
    LeaveCriticalSection(&g_Lock);
    DeInitCriticalSection();
    return (_NvAPI_Status)0;
}
