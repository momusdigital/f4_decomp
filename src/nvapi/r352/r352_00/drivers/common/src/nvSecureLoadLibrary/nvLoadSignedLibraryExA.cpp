#include "f4_common.h"

typedef void* HMODULE;

const wchar_t* CreateUnicodeStringFromAscii(const char*);
HMODULE __stdcall nvLoadSignedLibraryExW(const wchar_t*, uint32_t, int);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void*);

HMODULE nvLoadSignedLibraryExA(const char* fileName, unsigned long dwFlags, int checkForNvidiaSignature)
{
    HMODULE hResult = 0;
    const wchar_t* unicodeFileName = CreateUnicodeStringFromAscii(fileName);
    if (!fileName || unicodeFileName)
        hResult = nvLoadSignedLibraryExW(unicodeFileName, dwFlags, checkForNvidiaSignature);
    LocalFree(const_cast<wchar_t*>(unicodeFileName));
    return hResult;
}
