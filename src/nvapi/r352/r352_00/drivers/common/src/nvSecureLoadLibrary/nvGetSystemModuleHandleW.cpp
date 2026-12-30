#include "f4_common.h"

struct HINSTANCE;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) HINSTANCE* __stdcall GetModuleHandleW(const wchar_t* lpModuleName);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);

// True when a path contains a backslash or slash
int ContainsPathSeparator(const wchar_t* pszPath);
// Builds the LocalAlloc'd full path of a module in the system directory
wchar_t* CreateSystemFilePath(const wchar_t* pszModuleName);

// src: PC_PDB_2019 0x14296b520 (handle of an already loaded system-directory module)
extern "C" HINSTANCE* __cdecl nvGetSystemModuleHandleW(const wchar_t* fileName)
{
    HINSTANCE* hResult = 0;

    SetLastError(0);

    if (ContainsPathSeparator(fileName))
    {
        SetLastError(0xa0);
    }
    else
    {
        wchar_t* systemFilePath = CreateSystemFilePath(fileName);

        if (!fileName || systemFilePath)
        {
            hResult = GetModuleHandleW(systemFilePath);
        }

        LocalFree(systemFilePath);
    }

    return hResult;
}
