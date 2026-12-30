#include "f4_common.h"
#include <string.h>

// src: reasoned name unknown; kept as the placeholder (true when a path contains a backslash or slash)
int ContainsPathSeparator(const wchar_t* szFileName)
{
    if (szFileName)
    {
        for (unsigned int i = 0; i < wcslen(szFileName); i++)
        {
            if (szFileName[i] == L'\\' || szFileName[i] == L'/')
                return 1;
        }
    }
    return 0;
}
