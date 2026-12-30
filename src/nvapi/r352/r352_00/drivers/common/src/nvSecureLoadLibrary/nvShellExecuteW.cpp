#include "f4_common.h"

struct HINSTANCE;
struct HWND;

typedef HINSTANCE* (__stdcall* LocalShellExecuteW)(HWND* hwnd, const wchar_t* lpOperation,
    const wchar_t* lpFile, const wchar_t* lpParameters, const wchar_t* lpDirectory, int nShowCmd);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE* hModule, const char* lpProcName);
extern "C" HINSTANCE* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the file name or command line may be started
int ValidateCreateProcessParameters(const wchar_t* lpApplicationName, const wchar_t* lpCommandLine, unsigned long dwSecureFlags);

extern const wchar_t nvShellExecuteW_data[];                    // L"shell32.dll"
extern HINSTANCE* hModShell32;               // shell32, loaded on first use
extern LocalShellExecuteW pfnShellExecuteW;            // its ShellExecuteW

// src: PC_PDB_2019 0x14296c510 (ShellExecuteW after the secure-load checks)
extern "C" HINSTANCE* __cdecl nvShellExecuteW(HWND* hwnd, const wchar_t* lpOperation, const wchar_t* lpFile,
    const wchar_t* lpParameters, const wchar_t* lpDirectory, int nShowCmd, int checkForNvidiaSignature)
{
    SetLastError(0);

    if (!ValidateCreateProcessParameters(lpFile, lpParameters, checkForNvidiaSignature))
    {
        return 0;
    }

    if (hModShell32 == 0)
    {
        hModShell32 = nvLoadSystemLibraryExW(nvShellExecuteW_data, 0);
        if (hModShell32 == 0)
        {
            return 0;
        }
    }

    if (pfnShellExecuteW == 0)
    {
        pfnShellExecuteW = (LocalShellExecuteW)GetProcAddress(hModShell32, "ShellExecuteW");
        if (pfnShellExecuteW == 0)
        {
            return 0;
        }
    }

    return pfnShellExecuteW(hwnd, lpOperation, lpFile, lpParameters, lpDirectory, nShowCmd);
}
