#include "f4_common.h"

// strsafe.h StringValidateDestAndLengthW
long StringValidateDestAndLengthW(const wchar_t* pszDest, size_t cchDest, size_t* pcchDestLength, size_t cchMax);
// strsafe.h StringCopyWorkerW
long StringCopyWorkerW(wchar_t* pszDest, size_t cchDest, size_t* pcchNewDestLength, const wchar_t* pszSrc, size_t cchToCopy);

// src: PC_PDB_2019 0x14296e5d0 (strsafe.h: appends a string to a sized buffer)
extern "C" long __stdcall StringCchCatW(wchar_t* pszDest, size_t cchDest, const wchar_t* pszSrc)
{
    long hr;
    size_t cchDestLength;

    hr = StringValidateDestAndLengthW(pszDest, cchDest, &cchDestLength, 2147483647);

    if (hr >= 0)
    {
        hr = StringCopyWorkerW(pszDest + cchDestLength, cchDest - cchDestLength, 0, pszSrc, 2147483647);
    }

    return hr;
}
