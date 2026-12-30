#include "f4_common.h"
#include <string.h>

extern "C" __declspec(dllimport) unsigned int __stdcall GetSystemDirectoryW(wchar_t* lpBuffer, unsigned int uSize);
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);

// src: reasoned name (nvapi secure-load helpers: LocalAlloc'd full path of a module in the system directory)
wchar_t* CreateSystemFilePath(const wchar_t* pszModuleName)
{
    unsigned int i;
    wchar_t* pszFullPath = 0;
    unsigned int cchSystemDir;

    if (pszModuleName)
    {
        cchSystemDir = GetSystemDirectoryW(pszFullPath, 0);
        pszFullPath = (wchar_t*)LocalAlloc(0x40, (cchSystemDir + 1 + wcslen(pszModuleName)) * sizeof(wchar_t));
        if (pszFullPath == 0)
        {
            return 0;
        }

        cchSystemDir = GetSystemDirectoryW(pszFullPath, cchSystemDir);
        if (pszFullPath[cchSystemDir - 1] != 0x5c)
        {
            pszFullPath[cchSystemDir] = 0x5c;
            cchSystemDir++;
        }

        for (i = 0; i < wcslen(pszModuleName); i++)
        {
            pszFullPath[cchSystemDir + i] = pszModuleName[i];
        }
    }

    return pszFullPath;
}
