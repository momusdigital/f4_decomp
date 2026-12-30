#include "f4_common.h"

struct SECURITY_ATTRIBUTES;
struct STARTUPINFOA;
struct PROCESS_INFORMATION;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) int __stdcall CreateProcessA(const char* lpApplicationName, char* lpCommandLine,
    SECURITY_ATTRIBUTES* lpProcessAttributes, SECURITY_ATTRIBUTES* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const char* lpCurrentDirectory,
    STARTUPINFOA* lpStartupInfo, PROCESS_INFORMATION* lpProcessInformation);

// Checks that the executable named by the application name or command line may be started
int ValidateCreateProcessParameters(const wchar_t* lpApplicationName, wchar_t* lpCommandLine, unsigned long dwSecureFlags);
// Converts an ANSI string to a LocalAlloc'd wide string
wchar_t* CreateUnicodeStringFromAscii(const char* pszString);

// src: PC_PDB_2019 0x14296bfb0 (CreateProcessA after the secure-load checks)
extern "C" int __cdecl nvCreateProcessA(const char* lpApplicationName, char* lpCommandLine,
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

    return CreateProcessA(lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes, bInheritHandles,
                          dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo, lpProcessInformation);
}
