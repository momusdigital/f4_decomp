#include "f4_common.h"

struct HINSTANCE;
struct HWND;

typedef HINSTANCE* (__stdcall* LocalShellExecuteA)(HWND* hwnd, const char* lpOperation,
    const char* lpFile, const char* lpParameters, const char* lpDirectory, int nShowCmd);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE* hModule, const char* lpProcName);
extern "C" HINSTANCE* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the file name or command line may be started
int ValidateCreateProcessParameters(const wchar_t* lpApplicationName, const wchar_t* lpCommandLine, unsigned long dwSecureFlags);
// Converts an ANSI string to a LocalAlloc'd wide string
wchar_t* CreateUnicodeStringFromAscii(const char* pszString);

extern const wchar_t nvShellExecuteA_data[];                    // L"shell32.dll"
extern HINSTANCE* hModShell32;               // shell32, loaded on first use
extern LocalShellExecuteA pfnShellExecuteA;            // its ShellExecuteA

// src: PC_PDB_2019 0x14296c3c0 (ShellExecuteA after the secure-load checks)
extern "C" HINSTANCE* __cdecl nvShellExecuteA(HWND* hwnd, const char* lpOperation, const char* lpFile,
    const char* lpParameters, const char* lpDirectory, int nShowCmd, int checkForNvidiaSignature)
{
    wchar_t* unicodeApplicationName = 0;
    wchar_t* unicodeCommandLine = 0;

    SetLastError(0);

    if (lpFile)
    {
        unicodeApplicationName = CreateUnicodeStringFromAscii(lpFile);
    }
    if (lpParameters)
    {
        unicodeCommandLine = CreateUnicodeStringFromAscii(lpParameters);
    }

    if (!ValidateCreateProcessParameters(unicodeApplicationName, unicodeCommandLine, checkForNvidiaSignature))
    {
        LocalFree(unicodeApplicationName);
        LocalFree(unicodeCommandLine);
        return 0;
    }

    LocalFree(unicodeApplicationName);
    LocalFree(unicodeCommandLine);

    if (hModShell32 == 0)
    {
        hModShell32 = nvLoadSystemLibraryExW(nvShellExecuteA_data, 0);
        if (hModShell32 == 0)
        {
            return 0;
        }
    }

    if (pfnShellExecuteA == 0)
    {
        pfnShellExecuteA = (LocalShellExecuteA)GetProcAddress(hModShell32, "ShellExecuteA");
        if (pfnShellExecuteA == 0)
        {
            return 0;
        }
    }

    return pfnShellExecuteA(hwnd, lpOperation, lpFile, lpParameters, lpDirectory, nShowCmd);
}
