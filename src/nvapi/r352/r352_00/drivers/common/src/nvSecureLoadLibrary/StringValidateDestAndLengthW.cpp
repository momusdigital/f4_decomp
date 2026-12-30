#include "f4_common.h"

// strsafe.h StringValidateDestW
long StringValidateDestW(const wchar_t* pszDest, size_t cchDest, size_t cchMax);
// strsafe.h StringLengthWorkerW
long StringLengthWorkerW(const wchar_t* psz, size_t cchMax, size_t* pcchLength);

// src: reasoned name unknown; kept as the placeholder (strsafe.h's StringValidateDestAndLengthW)
long StringValidateDestAndLengthW(const wchar_t* pszDest, size_t cchDest, size_t* pcchDestLength, size_t cchMax)
{
    long hr;

    hr = StringValidateDestW(pszDest, cchDest, cchMax);

    if (hr >= 0)
    {
        hr = StringLengthWorkerW(pszDest, cchDest, pcchDestLength);
    }
    else
    {
        *pcchDestLength = 0;
    }

    return hr;
}
