#include "f4_common.h"

struct HINSTANCE;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);

extern "C" HINSTANCE* __cdecl nvLoadLibraryExW(const wchar_t* pszFileName, int bReserved, unsigned long dwFlags);

// Converts an ANSI string to a LocalAlloc'd wide string
wchar_t* CreateUnicodeStringFromAscii(const char* pszString);

// src: PC_PDB_2019 0x14296bbe0 (ANSI form of nvLoadLibraryExW)
extern "C" HINSTANCE* __cdecl nvLoadLibraryExA(const char* fileName, unsigned long dwFlags, int checkForNvidiaSignature)
{
    HINSTANCE* hResult = 0;
    wchar_t* unicodeFileName = 0;

    if (fileName == 0)
    {
        SetLastError(0x57);
        return 0;
    }

    unicodeFileName = CreateUnicodeStringFromAscii(fileName);
    if (unicodeFileName != 0)
    {
        hResult = nvLoadLibraryExW(unicodeFileName, dwFlags, checkForNvidiaSignature);
    }

    LocalFree(unicodeFileName);
    return hResult;
}
