#include "f4_common.h"

struct HINSTANCE;

extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" HINSTANCE* __cdecl nvGetSystemModuleHandleW(const wchar_t* pszModuleName);

// Converts an ANSI string to a LocalAlloc'd wide string (null for a null input or on failure)
wchar_t* CreateUnicodeStringFromAscii(const char* pszString);

// src: PC_PDB_2019 0x14296b5a0 (ANSI form of nvGetSystemModuleHandleW)
extern "C" HINSTANCE* __cdecl nvGetSystemModuleHandleA(const char* fileName)
{
    HINSTANCE* hResult = 0;
    wchar_t* unicodeFileName = CreateUnicodeStringFromAscii(fileName);

    if (!fileName || unicodeFileName)
    {
        hResult = nvGetSystemModuleHandleW(unicodeFileName);
    }

    LocalFree(unicodeFileName);
    return hResult;
}
