#include "f4_common.h"

struct HINSTANCE;
struct SECURITY_ATTRIBUTES;
struct STARTUPINFOA;
struct PROCESS_INFORMATION;

typedef int (__stdcall* LocalCreateProcessAsUserA)(void* hToken, const char* lpApplicationName,
    char* lpCommandLine, SECURITY_ATTRIBUTES* lpProcessAttributes,
    SECURITY_ATTRIBUTES* lpThreadAttributes, int bInheritHandles, unsigned long dwCreationFlags,
    void* lpEnvironment, const char* lpCurrentDirectory, STARTUPINFOA* lpStartupInfo,
    PROCESS_INFORMATION* lpProcessInformation);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE* hModule, const char* lpProcName);
extern "C" HINSTANCE* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the application name or command line may be started
int ValidateCreateProcessParameters(const wchar_t* lpApplicationName, wchar_t* lpCommandLine, unsigned long dwSecureFlags);
// Converts an ANSI string to a LocalAlloc'd wide string
wchar_t* CreateUnicodeStringFromAscii(const char* pszString);

extern const wchar_t nvCreateProcessAsUserA_data[];                       // L"advapi32.dll"
extern HINSTANCE* hModAdvapi32;                  // advapi32, loaded on first use
extern LocalCreateProcessAsUserA pfnCreateProcessAsUserA;        // its CreateProcessAsUserA

// src: PC_PDB_2019 0x14296c210 (CreateProcessAsUserA after the secure-load checks)
extern "C" int __cdecl nvCreateProcessAsUserA(void* hToken, const char* lpApplicationName, char* lpCommandLine,
    SECURITY_ATTRIBUTES* lpProcessAttributes, SECURITY_ATTRIBUTES* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const char* lpCurrentDirectory,
    STARTUPINFOA* lpStartupInfo, int checkForNvidiaSignature, PROCESS_INFORMATION* lpProcessInformation)
{
    wchar_t* unicodeApplicationName = 0;
    wchar_t* unicodeCommandLine = 0;

    SetLastError(0);

    if (lpApplicationName)
    {
        unicodeApplicationName = CreateUnicodeStringFromAscii(lpApplicationName);
    }
    if (lpCommandLine)
    {
        unicodeCommandLine = CreateUnicodeStringFromAscii(lpCommandLine);
    }

    if (!ValidateCreateProcessParameters(unicodeApplicationName, unicodeCommandLine, checkForNvidiaSignature))
    {
        LocalFree(unicodeApplicationName);
        LocalFree(unicodeCommandLine);
        return 0;
    }

    LocalFree(unicodeApplicationName);
    LocalFree(unicodeCommandLine);

    if (hModAdvapi32 == 0)
    {
        hModAdvapi32 = nvLoadSystemLibraryExW(nvCreateProcessAsUserA_data, 0);
        if (hModAdvapi32 == 0)
        {
            return 0;
        }
    }

    if (pfnCreateProcessAsUserA == 0)
    {
        pfnCreateProcessAsUserA = (LocalCreateProcessAsUserA)GetProcAddress(hModAdvapi32, "CreateProcessAsUserA");
        if (pfnCreateProcessAsUserA == 0)
        {
            return 0;
        }
    }

    return pfnCreateProcessAsUserA(hToken, lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes,
                         bInheritHandles, dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo,
                         lpProcessInformation);
}
