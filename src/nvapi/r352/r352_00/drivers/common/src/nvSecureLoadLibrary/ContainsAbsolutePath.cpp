#include "f4_common.h"
extern "C" int __cdecl isalpha(int c);   // the statically linked CRT copy

// src: reasoned name (nvapi secure-load helpers: is the module name a full path?)
int ContainsAbsolutePath(const wchar_t* szFileName)
{
    if (szFileName == 0)
    {
        return 0;
    }

    if (szFileName[0] == 0x5c || szFileName[0] == 0x2f)
    {
        return 1;
    }

    if (isalpha(szFileName[0]) && szFileName[1] == 0x3a && (szFileName[2] == 0x5c || szFileName[2] == 0x2f))
    {
        return 1;
    }

    return 0;
}
