#include "f4_common.h"

struct SECURITY_ATTRIBUTES;

extern "C" __declspec(dllimport) void* __stdcall CreateFileW(const wchar_t* lpFileName, unsigned long dwDesiredAccess,
    unsigned long dwShareMode, SECURITY_ATTRIBUTES* lpSecurityAttributes, unsigned long dwCreationDisposition,
    unsigned long dwFlagsAndAttributes, void* hTemplateFile);

// src: reasoned name unknown; kept as the placeholder (opens an existing file for shared reading)
void* LockFileForGenericReadAccess(const wchar_t* szFilePath)
{
    return CreateFileW(szFilePath, 0x80000000, 1, 0, 3, 0, 0);
}
