// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };

struct HINSTANCE__;
struct _RTL_CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__* module);

void InitCriticalSection();
void DeInitCriticalSection();

extern _RTL_CRITICAL_SECTION g_Lock;
extern void* (*g_nvapi_lpNvAPI_pepQueryInterface)(unsigned int id);
extern HINSTANCE__* g_nvapi_HModule[];
extern bool g_nvapi_moduleUnloadPending[];
extern int g_module_numApiInUse[];
extern unsigned long g_module_RefCount[];

// src: PC_PDB_2019 0x142938590
extern "C" _NvAPI_Status NvAPI_Power_Unload()
{
    InitCriticalSection();
    _NvAPI_Status (*nvapiUnload)() = 0;
    g_nvapi_moduleUnloadPending[1] = true;
    if (g_nvapi_HModule[1] == 0 || g_nvapi_lpNvAPI_pepQueryInterface == 0)
    {
        g_nvapi_moduleUnloadPending[1] = false;
        return (_NvAPI_Status)-4;
    }
    if (g_module_numApiInUse[1] != 0)
    {
        g_nvapi_moduleUnloadPending[1] = false;
        return (_NvAPI_Status)-1;
    }
    EnterCriticalSection(&g_Lock);
    g_module_RefCount[1]--;
    if (g_module_RefCount[1] != 0)
    {
        LeaveCriticalSection(&g_Lock);
        return (_NvAPI_Status)0;
    }
    g_nvapi_lpNvAPI_pepQueryInterface = 0;
    FreeLibrary(g_nvapi_HModule[1]);
    g_nvapi_HModule[1] = 0;
    g_module_numApiInUse[1] = 0;
    g_module_RefCount[1] = 0;
    LeaveCriticalSection(&g_Lock);
    DeInitCriticalSection();
    g_nvapi_moduleUnloadPending[1] = false;
    return (_NvAPI_Status)0;
}
