#include "f4_common.h"

struct SECURITY_ATTRIBUTES;
struct STARTUPINFOW;
struct PROCESS_INFORMATION;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) int __stdcall CreateProcessW(const wchar_t* lpApplicationName, wchar_t* lpCommandLine,
    SECURITY_ATTRIBUTES* lpProcessAttributes, SECURITY_ATTRIBUTES* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const wchar_t* lpCurrentDirectory,
    STARTUPINFOW* lpStartupInfo, PROCESS_INFORMATION* lpProcessInformation);

// Checks that the executable named by the application name or command line may be started
int ValidateCreateProcessParameters(const wchar_t* lpApplicationName, wchar_t* lpCommandLine, unsigned long dwSecureFlags);

// src: PC_PDB_2019 0x14296bc70 (CreateProcessW after the secure-load checks)
extern "C" int __cdecl nvCreateProcessW(const wchar_t* lpApplicationName, wchar_t* lpCommandLine,
    SECURITY_ATTRIBUTES* lpProcessAttributes, SECURITY_ATTRIBUTES* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const wchar_t* lpCurrentDirectory,
    STARTUPINFOW* lpStartupInfo, int checkForNvidiaSignature, PROCESS_INFORMATION* lpProcessInformation)
{
    SetLastError(0);

    if (!ValidateCreateProcessParameters(lpApplicationName, lpCommandLine, checkForNvidiaSignature))
    {
        return 0;
    }

    return CreateProcessW(lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes, bInheritHandles,
                          dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo, lpProcessInformation);
}
