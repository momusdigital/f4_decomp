#include "f4_common.h"
#include <windows.h>
#include <shellapi.h>

typedef BOOL (WINAPI *ShellExecuteExAFn)(SHELLEXECUTEINFOA*);

extern HMODULE hModShell32;
extern ShellExecuteExAFn pfnShellExecuteExA;
extern const wchar_t nvShellExecuteExA_data[];
extern const char str_ShellExecuteExA[];

extern "C" wchar_t* CreateUnicodeStringFromAscii(const char* text);
extern "C" BOOL ValidateCreateProcessParameters(const wchar_t* commandLine, const wchar_t* applicationName, uint32_t checkSignature);
extern "C" HMODULE nvLoadSystemLibraryExW(const wchar_t* libraryName, void* unused);

// src: PC_PDB_2019 0x14296c5f0
extern "C" BOOL nvShellExecuteExA(SHELLEXECUTEINFOA* pExecInfo, BOOL checkForNvidiaSignature)
{
    wchar_t* unicodeApplicationName = 0;
    wchar_t* unicodeCommandLine = 0;

    SetLastError(0);
    if (pExecInfo == 0)
    {
        SetLastError(0xa0);
        return FALSE;
    }

    if (pExecInfo->lpFile != 0)
        unicodeApplicationName = CreateUnicodeStringFromAscii(pExecInfo->lpFile);

    if (pExecInfo->lpParameters != 0)
        unicodeCommandLine = CreateUnicodeStringFromAscii(pExecInfo->lpParameters);

    if (!ValidateCreateProcessParameters(unicodeApplicationName, unicodeCommandLine, checkForNvidiaSignature))
    {
        LocalFree(unicodeApplicationName);
        LocalFree(unicodeCommandLine);
        return FALSE;
    }

    LocalFree(unicodeApplicationName);
    LocalFree(unicodeCommandLine);

    if (hModShell32 == 0)
    {
        hModShell32 = nvLoadSystemLibraryExW(nvShellExecuteExA_data, 0);
        if (hModShell32 == 0)
            return FALSE;
    }

    if (pfnShellExecuteExA == 0)
    {
        pfnShellExecuteExA = (ShellExecuteExAFn)GetProcAddress(hModShell32, str_ShellExecuteExA);
        if (pfnShellExecuteExA == 0)
            return FALSE;
    }

    return pfnShellExecuteExA(pExecInfo);
}
