#include "f4_common.h"

extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" int __cdecl nvVerifyFileSignatureW(const wchar_t* pszFileName, void* pSignerInfo);

// Converts an ANSI string to a LocalAlloc'd wide string (null for a null input or on failure)
wchar_t* CreateUnicodeStringFromAscii(const char* pszString);

// src: PC_PDB_2019 0x14296d9b0 (verifies a file's signature, ANSI name)
extern "C" int __cdecl nvVerifyFileSignatureA(const char* fileName, void* pSignedByNvidia)
{
    int bResult = 0;
    wchar_t* unicodeFileName = CreateUnicodeStringFromAscii(fileName);

    if (!fileName || unicodeFileName)
    {
        bResult = nvVerifyFileSignatureW(unicodeFileName, pSignedByNvidia);
    }

    LocalFree(unicodeFileName);
    return bResult;
}
