#include "f4_common.h"

struct HINSTANCE;

extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE* hLibModule);

// The system modules the secure-load wrappers load on first use, and the entry points cached from each
extern HINSTANCE* hModShell32;   // shell32
extern void* pfnSHGetFolderPath;
extern void* pfnShellExecuteA;
extern void* pfnShellExecuteW;
extern void* pfnShellExecuteExA;
extern void* pfnShellExecuteExW;
extern HINSTANCE* hModNtDll;
extern void* pfnLdrUnlockLoaderLock;
extern void* pfnLdrLockLoaderLock;
extern HINSTANCE* hModAdvapi32;   // advapi32
extern void* pfnRegOpenKeyExW;
extern void* pfnRegEnumValueW;
extern void* pfnRegCloseKey;
extern void* pfnCreateProcessAsUserW;
extern void* pfnCreateProcessAsUserA;
extern HINSTANCE* hModOle32;
extern void* pfnStringFromGUID2;
extern HINSTANCE* hModCrypt32;
extern void* pfnCryptMsgClose;
extern void* pfnCertCloseStore;
extern void* pfnCertFreeCertificateContext;
extern void* pfnCertFindCertificateInStore;
extern void* pfnCryptMsgGetParam;
extern void* pfnCryptQueryObject;
extern void* pfnCertGetNameStringA;
extern void* pfnCryptDecodeObject;

// src: PC_PDB_2019 0x14296da20 (frees the modules and cached entry points of the secure-load wrappers)
extern "C" void __cdecl nvReleaseSecureLoadLibraryResources()
{
    if (hModShell32 != 0)
    {
        pfnSHGetFolderPath = 0;
        pfnShellExecuteA = 0;
        pfnShellExecuteW = 0;
        pfnShellExecuteExA = 0;
        pfnShellExecuteExW = 0;
        FreeLibrary(hModShell32);
        hModShell32 = 0;
    }

    if (hModNtDll != 0)
    {
        pfnLdrUnlockLoaderLock = 0;
        pfnLdrLockLoaderLock = 0;
        FreeLibrary(hModNtDll);
        hModNtDll = 0;
    }

    if (hModAdvapi32 != 0)
    {
        pfnRegOpenKeyExW = 0;
        pfnRegEnumValueW = 0;
        pfnRegCloseKey = 0;
        pfnCreateProcessAsUserW = 0;
        pfnCreateProcessAsUserA = 0;
        FreeLibrary(hModAdvapi32);
        hModAdvapi32 = 0;
    }

    if (hModOle32 != 0)
    {
        pfnStringFromGUID2 = 0;
        FreeLibrary(hModOle32);
        hModOle32 = 0;
    }

    if (hModCrypt32 != 0)
    {
        pfnCryptMsgClose = 0;
        pfnCertCloseStore = 0;
        pfnCertFreeCertificateContext = 0;
        pfnCertFindCertificateInStore = 0;
        pfnCryptMsgGetParam = 0;
        pfnCryptQueryObject = 0;
        pfnCertGetNameStringA = 0;
        pfnCryptDecodeObject = 0;
        FreeLibrary(hModCrypt32);
        hModCrypt32 = 0;
    }
}
