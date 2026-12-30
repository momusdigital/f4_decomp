// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct HINSTANCE__;
struct _RTL_CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__* module);

extern "C" HINSTANCE__* nvLoadSystemLibraryExW(const wchar_t* fileName, unsigned long dwFlags);
extern "C" HINSTANCE__* nvLoadSystemLibraryExA(const char* fileName, unsigned long dwFlags);
void InitCriticalSection();
_NvAPI_Status Module_InitializeHelper(HINSTANCE__* hMod, _NVAPI_MODULE_ID moduleId);

extern _RTL_CRITICAL_SECTION g_Lock;
extern HINSTANCE__* g_nvapi_HModule[];
extern unsigned long g_module_RefCount[];

// src: PC_PDB_2019 0x142938200
_NvAPI_Status LoadModule(_NVAPI_MODULE_ID moduleId)
{
    InitCriticalSection();
    EnterCriticalSection(&g_Lock);
    if (g_nvapi_HModule[moduleId] == 0)
    {
        _NvAPI_Status ret;
        HINSTANCE__* hMod;
        if (moduleId == 0)
            hMod = nvLoadSystemLibraryExW(L"nvapi64.dll", 0);
        else
            hMod = nvLoadSystemLibraryExA("nvpowerapi.dll", 0);
        if (hMod == 0)
        {
            LeaveCriticalSection(&g_Lock);
            return (_NvAPI_Status)-2;
        }
        ret = Module_InitializeHelper(hMod, moduleId);
        if (ret != 0)
        {
            FreeLibrary(hMod);
            LeaveCriticalSection(&g_Lock);
            return ret;
        }
        g_nvapi_HModule[moduleId] = hMod;
        g_module_RefCount[moduleId] = 1;
    }
    LeaveCriticalSection(&g_Lock);
    return (_NvAPI_Status)0;
}
