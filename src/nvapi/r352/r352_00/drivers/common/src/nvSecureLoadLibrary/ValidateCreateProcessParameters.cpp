#include <stddef.h>

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, size_t cb);
extern "C" size_t __cdecl wcslen(const wchar_t* psz);
extern "C" wchar_t* __cdecl wcstok(wchar_t* psz, const wchar_t* pszDelimiters);   // the statically linked CRT copy

int StartsWithChar(const wchar_t* psz, wchar_t ch);
// Is the module name a full path?
int ContainsAbsolutePath(const wchar_t* pszFileName);
// Does the module lie in a trusted location?
int IsTrustedLocation(const wchar_t* pszFileName);
// Is the file signed (optionally by NVIDIA)?
int VerifySignature(const wchar_t* pszFileName, unsigned long dwSecureFlags);

extern const wchar_t Delimiter[];   // L"\""
extern const wchar_t ValidateCreateProcessParameters_data[];   // L" "

// src: reasoned name (nvapi secure-load helpers: may the executable named by these process arguments be started?)
int ValidateCreateProcessParameters(const wchar_t* lpApplicationName, const wchar_t* lpCommandLine, int checkForNvidiaSignature)
{
    wchar_t* pCommandLine = 0;
    wchar_t* pApp = 0;
    int bValid = 0;
    unsigned long dwLastError = 0;
    size_t size = 0;

    SetLastError(0);

    pApp = (wchar_t*)lpApplicationName;
    if (lpApplicationName == 0)
    {
        if (lpCommandLine == 0)
        {
            SetLastError(0x57);
            return bValid;
        }

        size = (wcslen(lpCommandLine) + 1) * sizeof(wchar_t);
        pCommandLine = (wchar_t*)LocalAlloc(0x40, size);
        if (pCommandLine == 0)
        {
            return bValid;
        }

        memcpy(pCommandLine, lpCommandLine, size);
        if (StartsWithChar(pCommandLine, 0x22))
        {
            pApp = wcstok(pCommandLine, Delimiter);
        }
        else
        {
            pApp = wcstok(pCommandLine, ValidateCreateProcessParameters_data);
        }
    }

    if (pApp == 0)
    {
        LocalFree(pCommandLine);
        SetLastError(0x57);
        return bValid;
    }

    if (!ContainsAbsolutePath(pApp))
    {
        LocalFree(pCommandLine);
        SetLastError(0xa0);
        return bValid;
    }

    if (IsTrustedLocation(pApp))
    {
        LocalFree(pCommandLine);
        return 1;
    }

    bValid = VerifySignature(pApp, checkForNvidiaSignature);
    if (!bValid)
    {
        dwLastError = GetLastError();
    }

    LocalFree(pCommandLine);

    if (!bValid)
    {
        SetLastError(dwLastError);
    }

    return bValid;
}
