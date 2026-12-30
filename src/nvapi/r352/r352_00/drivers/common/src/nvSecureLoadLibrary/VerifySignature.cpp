#include "f4_common.h"

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" int __cdecl nvVerifyFileSignatureW(const wchar_t* pszFileName, int* pbSignedByNvidia);

// Second chance for a file whose signature check failed (given the failure code)
int OverrideSignatureVerificationFailure(const wchar_t* pszFileName, unsigned long dwError);

// src: reasoned name (nvapi secure-load helpers: is the file signed, optionally by NVIDIA?)
int VerifySignature(const wchar_t* filePath, int checkForNvidiaSignature)
{
    int bSignatureVerified;
    int bSignedByNvidia;

    bSignedByNvidia = 0;
    bSignatureVerified = 0;

    bSignatureVerified = nvVerifyFileSignatureW(filePath, checkForNvidiaSignature ? &bSignedByNvidia : 0);
    if (bSignatureVerified && checkForNvidiaSignature && !bSignedByNvidia)
    {
        SetLastError(0x80092009);
        bSignatureVerified = 0;
    }

    if (!bSignatureVerified && !OverrideSignatureVerificationFailure(filePath, GetLastError()))
    {
        return 0;
    }
    return 1;
}
