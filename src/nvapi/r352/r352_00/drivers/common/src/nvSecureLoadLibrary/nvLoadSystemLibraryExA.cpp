#include "f4_common.h"

typedef void* HMODULE;

const wchar_t* CreateUnicodeStringFromAscii(const char* name);
HMODULE __stdcall nvLoadSystemLibraryExW(const wchar_t* name, uint32_t flags);
extern void* (__stdcall *imp_LocalFree)(void* hMem);

HMODULE nvLoadSystemLibraryExA(const char* fileName, unsigned long dwFlags)
{
    HMODULE hResult = 0;
    const wchar_t* unicodeFileName = CreateUnicodeStringFromAscii(fileName);
    if (!fileName || unicodeFileName)
        hResult = nvLoadSystemLibraryExW(unicodeFileName, dwFlags);
    imp_LocalFree((void*)unicodeFileName);
    return hResult;
}
