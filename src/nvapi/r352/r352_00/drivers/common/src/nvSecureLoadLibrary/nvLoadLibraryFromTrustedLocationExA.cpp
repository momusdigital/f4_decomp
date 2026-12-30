#include "f4_common.h"

typedef void* HMODULE;

const wchar_t* CreateUnicodeStringFromAscii(const char* name);
HMODULE __stdcall nvLoadLibraryFromTrustedLocationExW(const wchar_t* name, uint32_t flags);
extern void* (__stdcall *imp_LocalFree)(void* hMem);

HMODULE nvLoadLibraryFromTrustedLocationExA(const char* filePath, unsigned long dwFlags)
{
    HMODULE hResult = 0;
    const wchar_t* unicodeFilePath = CreateUnicodeStringFromAscii(filePath);
    if (!filePath || unicodeFilePath)
        hResult = nvLoadLibraryFromTrustedLocationExW(unicodeFilePath, dwFlags);
    imp_LocalFree((void*)unicodeFilePath);
    return hResult;
}
