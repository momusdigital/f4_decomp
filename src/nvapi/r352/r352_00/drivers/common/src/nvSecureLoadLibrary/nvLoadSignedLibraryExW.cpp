#include "f4_common.h"

struct HINSTANCE;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) HINSTANCE* __stdcall LoadLibraryExW(const wchar_t* lpLibFileName, void* hFile, unsigned long dwFlags);
extern "C" int __cdecl nvVerifyFileSignatureW(const wchar_t* pszFileName, int* pbSignedByNvidia);

// Resolves the module name to the LocalAlloc'd full path LoadLibraryEx would load
wchar_t* ResolveLibraryPath(const wchar_t* pszFileName, unsigned long dwFlags);
// Opens the file so it cannot be replaced while it is checked and loaded
void* LockFileForGenericReadAccess(const wchar_t* pszPath);
// Second chance for a file whose signature check failed (given the failure code)
int OverrideSignatureVerificationFailure(const wchar_t* pszFileName, unsigned long dwError);

// src: PC_PDB_2019 0x14296b800 (loads a module only when its file is signed, optionally by NVIDIA)
extern "C" HINSTANCE* __cdecl nvLoadSignedLibraryExW(const wchar_t* fileName, unsigned long dwFlags, int checkForNvidiaSignature)
{
    wchar_t* resolvedFilePath = 0;
    void* hFileLock = (void*)-1;
    HINSTANCE* hResult = 0;

    SetLastError(0);

    resolvedFilePath = ResolveLibraryPath(fileName, dwFlags);
    if (resolvedFilePath == 0)
    {
        if (GetLastError() != 0x20)
        {
            SetLastError(0x7e);
        }
    }
    else
    {
        hFileLock = LockFileForGenericReadAccess(resolvedFilePath);
        if (hFileLock == (void*)-1)
        {
            LocalFree(resolvedFilePath);
            SetLastError(0x20);
        }
        else
        {
            int bSignatureVerified;
            int bSignedByNvidia = 0;

            bSignatureVerified = nvVerifyFileSignatureW(resolvedFilePath, checkForNvidiaSignature ? &bSignedByNvidia : 0);
            if (bSignatureVerified && checkForNvidiaSignature && !bSignedByNvidia)
            {
                SetLastError(0x80092009);
                bSignatureVerified = 0;
            }

            if (bSignatureVerified || OverrideSignatureVerificationFailure(resolvedFilePath, GetLastError()))
            {
                hResult = LoadLibraryExW(resolvedFilePath, 0, dwFlags & 0xffffe0f7);
            }

            LocalFree(resolvedFilePath);

            if (hFileLock != 0 && hFileLock != (void*)-1)
            {
                unsigned long lastError = GetLastError();
                CloseHandle(hFileLock);
                hFileLock = (void*)-1;
                SetLastError(lastError);
            }
        }
    }

    return hResult;
}
