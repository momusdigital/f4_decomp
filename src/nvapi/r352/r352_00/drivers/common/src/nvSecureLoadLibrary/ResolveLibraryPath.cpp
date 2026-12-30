#include "f4_common.h"

struct HINSTANCE;

typedef long (__stdcall* LocalLdrLockLoaderLock)(unsigned long Flags, unsigned long* Disposition, unsigned __int64* Cookie);
typedef long (__stdcall* LocalLdrUnlockLoaderLock)(unsigned long Flags, unsigned __int64 Cookie);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE* hModule, const char* lpProcName);
extern "C" __declspec(dllimport) HINSTANCE* __stdcall LoadLibraryExW(const wchar_t* lpLibFileName, void* hFile, unsigned long dwFlags);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE* hLibModule);
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(HINSTANCE* hModule, wchar_t* lpFilename, unsigned long nSize);
extern "C" HINSTANCE* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

extern const wchar_t ResolveLibraryPath_data[];                        // L"ntdll.dll"
extern HINSTANCE* hModNtDll;                   // ntdll, loaded on first use
extern LocalLdrLockLoaderLock pfnLdrLockLoaderLock;            // its LdrLockLoaderLock
extern LocalLdrUnlockLoaderLock pfnLdrUnlockLoaderLock;          // its LdrUnlockLoaderLock

// src: reasoned name (nvapi secure-load helpers: the LocalAlloc'd full path LoadLibraryEx would load for a module name)
wchar_t* ResolveLibraryPath(const wchar_t* pszFileName, unsigned long dwFlags)
{
    unsigned __int64 ulCookie = 0;
    HINSTANCE* hModule = 0;
    wchar_t* pszPath = 0;
    long status;

    if (hModNtDll == 0)
    {
        hModNtDll = nvLoadSystemLibraryExW(ResolveLibraryPath_data, 0);
        if (hModNtDll != 0)
        {
            pfnLdrLockLoaderLock = (LocalLdrLockLoaderLock)GetProcAddress(hModNtDll, "LdrLockLoaderLock");
            pfnLdrUnlockLoaderLock = (LocalLdrUnlockLoaderLock)GetProcAddress(hModNtDll, "LdrUnlockLoaderLock");
        }
    }

    if (pfnLdrLockLoaderLock == 0 || pfnLdrUnlockLoaderLock == 0)
    {
        return 0;
    }

    status = pfnLdrLockLoaderLock(0, 0, &ulCookie);
    if (status == 0)
    {
        hModule = LoadLibraryExW(pszFileName, 0, dwFlags | 1);
        if (hModule != 0)
        {
            unsigned int cchMax = 0x1000;
            unsigned int cch = 0x80;

            while (pszPath == 0 && cch < cchMax)
            {
                unsigned int cchCopied;

                cch <<= 1;
                pszPath = (wchar_t*)LocalAlloc(0x40, cch * sizeof(wchar_t));
                if (pszPath == 0)
                {
                    break;
                }

                cchCopied = GetModuleFileNameW(hModule, pszPath, cch);
                if (cchCopied == cch || GetLastError() == 0x7a)
                {
                    SetLastError(0);
                    LocalFree(pszPath);
                    pszPath = 0;
                }
            }

            FreeLibrary(hModule);
        }

        status = pfnLdrUnlockLoaderLock(0, ulCookie);
    }

    return pszPath;
}
