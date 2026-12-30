#include <stddef.h>

__declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);
size_t __cdecl strlen(const char* psz);

/* src: reasoned name (nvapi secure-load helpers: LocalAlloc'd wide copy of an ANSI string, null for a null input) */
wchar_t* CreateUnicodeStringFromAscii(const char* szAscii)
{
    unsigned int i;
    wchar_t* pResult = 0;

    if (szAscii)
    {
        pResult = LocalAlloc(0x40, (strlen(szAscii) + 1) * sizeof(wchar_t));
        if (pResult)
        {
            for (i = 0; i < strlen(szAscii); i++)
            {
                pResult[i] = szAscii[i];
            }
        }
    }

    return pResult;
}
