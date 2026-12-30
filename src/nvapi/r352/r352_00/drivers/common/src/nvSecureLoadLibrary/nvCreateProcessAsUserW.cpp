#include "f4_common.h"

struct HINSTANCE;
struct SECURITY_ATTRIBUTES;
struct STARTUPINFOW;
struct PROCESS_INFORMATION;

typedef int (__stdcall* LocalCreateProcessAsUserW)(void* hToken, const wchar_t* lpApplicationName,
    wchar_t* lpCommandLine, SECURITY_ATTRIBUTES* lpProcessAttributes,
    SECURITY_ATTRIBUTES* lpThreadAttributes, int bInheritHandles, unsigned long dwCreationFlags,
    void* lpEnvironment, const wchar_t* lpCurrentDirectory, STARTUPINFOW* lpStartupInfo,
    PROCESS_INFORMATION* lpProcessInformation);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE* hModule, const char* lpProcName);
extern "C" HINSTANCE* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the application name or command line may be started
int ValidateCreateProcessParameters(const wchar_t* lpApplicationName, wchar_t* lpCommandLine, unsigned long dwSecureFlags);

extern const wchar_t nvCreateProcessAsUserW_data[];                       // L"advapi32.dll"
extern HINSTANCE* hModAdvapi32;                  // advapi32, loaded on first use
extern LocalCreateProcessAsUserW pfnCreateProcessAsUserW;        // its CreateProcessAsUserW

// src: PC_PDB_2019 0x14296c0e0 (CreateProcessAsUserW after the secure-load checks)
extern "C" int __cdecl nvCreateProcessAsUserW(void* hToken, const wchar_t* lpApplicationName, wchar_t* lpCommandLine,
    SECURITY_ATTRIBUTES* lpProcessAttributes, SECURITY_ATTRIBUTES* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const wchar_t* lpCurrentDirectory,
    STARTUPINFOW* lpStartupInfo, int checkForNvidiaSignature, PROCESS_INFORMATION* lpProcessInformation)
{
    SetLastError(0);

    if (!ValidateCreateProcessParameters(lpApplicationName, lpCommandLine, checkForNvidiaSignature))
    {
        return 0;
    }

    if (hModAdvapi32 == 0)
    {
        hModAdvapi32 = nvLoadSystemLibraryExW(nvCreateProcessAsUserW_data, 0);
        if (hModAdvapi32 == 0)
        {
            return 0;
        }
    }

    if (pfnCreateProcessAsUserW == 0)
    {
        pfnCreateProcessAsUserW = (LocalCreateProcessAsUserW)GetProcAddress(hModAdvapi32, "CreateProcessAsUserW");
        if (pfnCreateProcessAsUserW == 0)
        {
            return 0;
        }
    }

    return pfnCreateProcessAsUserW(hToken, lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes,
                         bInheritHandles, dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo,
                         lpProcessInformation);
}
