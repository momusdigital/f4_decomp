#include "f4_common.h"

// src: reasoned name unknown; kept as the placeholder (strsafe.h's StringValidateDestW: checks a destination buffer size)
long StringValidateDestW(const wchar_t* pszDest, size_t cchDest, size_t cchMax)
{
    long hr = 0;

    if ((cchDest == 0) || (cchDest > cchMax))
    {
        hr = (long)0x80070057L;
    }

    return hr;
}
