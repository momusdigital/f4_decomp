#include "f4_common.h"

struct HINSTANCE;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) HINSTANCE* __stdcall LoadLibraryExW(const wchar_t* lpLibFileName, void* hFile, unsigned long dwFlags);

// Does the name contain a path separator?
int ContainsPathSeparator(const wchar_t* pszPath);
// Builds the LocalAlloc'd full path of a module in the system directory
wchar_t* CreateSystemFilePath(const wchar_t* pszModuleName);

// src: PC_PDB_2019 0x14296b600 (loads a module by bare name from the system directory only)
extern "C" HINSTANCE* __cdecl nvLoadSystemLibraryExW(const wchar_t* fileName, unsigned long dwFlags)
{
    HINSTANCE* hResult = 0;
    wchar_t* systemFilePath;

    SetLastError(0);

    if (ContainsPathSeparator(fileName))
    {
        SetLastError(0xa0);
    }
    else
    {
        systemFilePath = CreateSystemFilePath(fileName);
        if (!fileName || systemFilePath)
        {
            hResult = LoadLibraryExW(systemFilePath, 0, dwFlags & 0xffffe0f7);
        }

        LocalFree(systemFilePath);
    }

    return hResult;
}
