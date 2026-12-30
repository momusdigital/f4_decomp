#include "f4_common.h"

// src: reasoned name: the Windows SDK strsafe.h worker StringLengthWorkerW, compiled into nvapi.lib
long StringLengthWorkerW(const wchar_t* psz, size_t cchMax, size_t* pcchLength)
{
    long hr = 0;
    size_t cchOriginalMax = cchMax;

    while (cchMax && (*psz != L'\0'))
    {
        psz++;
        cchMax--;
    }

    if (cchMax == 0)
    {
        // the string is longer than cchMax
        hr = (long)0x80070057;
    }

    if (pcchLength)
    {
        if (hr >= 0)
        {
            *pcchLength = cchOriginalMax - cchMax;
        }
        else
        {
            *pcchLength = 0;
        }
    }

    return hr;
}
