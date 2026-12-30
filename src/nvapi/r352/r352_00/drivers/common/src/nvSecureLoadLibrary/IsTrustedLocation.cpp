#include <stddef.h>

struct OSVERSIONINFOEXW {
    unsigned long dwOSVersionInfoSize;
    unsigned long dwMajorVersion;
    unsigned long dwMinorVersion;
    unsigned long dwBuildNumber;
    unsigned long dwPlatformId;
    wchar_t szCSDVersion[128];
    unsigned short wServicePackMajor;
    unsigned short wServicePackMinor;
    unsigned short wSuiteMask;
    unsigned char wProductType;
    unsigned char wReserved;
};

extern "C" __declspec(dllimport) unsigned __int64 __stdcall VerSetConditionMask(unsigned __int64 ConditionMask, unsigned long TypeMask, unsigned char Condition);
extern "C" __declspec(dllimport) int __stdcall VerifyVersionInfoW(OSVERSIONINFOEXW* lpVersionInformation, unsigned long dwTypeMask, unsigned __int64 dwlConditionMask);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFullPathNameW(const wchar_t* lpFileName, unsigned long nBufferLength, wchar_t* lpBuffer, wchar_t** lpFilePart);
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" size_t __cdecl wcslen(const wchar_t* psz);
extern "C" int __cdecl _wcsnicmp(const wchar_t* psz1, const wchar_t* psz2, size_t cch);   // the statically linked CRT copy

// The LocalAlloc'd path of a shell folder (by CSIDL), using the shell32 entry points cached in apCache
wchar_t* CreateSHFolderFilePath(int nFolder, void* apCache);

extern OSVERSIONINFOEXW osVersionInfo;   // Windows 7 SP0, filled on first use
extern int bTrustAnyLocation;                          // 1 when the system is older than Windows 7
extern void* szFilePath_IsTrustedLocation;                        // shell32 entry points for CreateSHFolderFilePath

// src: reasoned name (nvapi secure-load helpers: does the file lie under the Windows or Program Files folders?)
int IsTrustedLocation(const wchar_t* szFilePath)
{
    unsigned long fullPathNameSize = 0;
    unsigned long fullPathNameChars = 0;
    wchar_t* fullPathName = 0;
    wchar_t* szWhiteListedLocation = 0;
    int bResult = 0;
    int nCSIDL_FoldersToCheck[3] = { 0x24, 0x26, 0x2a };
    int range = 3;
    int index = 0;

    if (osVersionInfo.dwOSVersionInfoSize == 0)
    {
        unsigned __int64 dwlConditionMask = VerSetConditionMask(VerSetConditionMask(VerSetConditionMask(0, 2, 3), 1, 3), 0x20, 3);
        osVersionInfo.dwOSVersionInfoSize = sizeof(osVersionInfo);
        osVersionInfo.dwMajorVersion = 6;
        osVersionInfo.dwMinorVersion = 1;
        osVersionInfo.wServicePackMajor = 0;
        bTrustAnyLocation = VerifyVersionInfoW(&osVersionInfo, 0x23, dwlConditionMask) ? 0 : 1;
    }

    if (bTrustAnyLocation)
    {
        return 1;
    }

    if (szFilePath == 0)
    {
        // nothing to check
    }
    else
    {
        fullPathNameSize = GetFullPathNameW(szFilePath, 0, 0, 0);
        if (fullPathNameSize == 0)
        {
            // the path cannot be resolved
        }
        else
        {
            fullPathName = (wchar_t*)LocalAlloc(0x40, fullPathNameSize * sizeof(wchar_t));
            if (fullPathName == 0)
            {
                // out of memory
            }
            else
            {
                fullPathNameChars = GetFullPathNameW(szFilePath, fullPathNameSize, fullPathName, 0);
                if (fullPathNameSize <= fullPathNameChars)
                {
                    // the path changed between the two calls
                }
                else
                {
                    for (index = 0; index < range; index++)
                    {
                        szWhiteListedLocation = CreateSHFolderFilePath(nCSIDL_FoldersToCheck[index], &szFilePath_IsTrustedLocation);
                        if (szWhiteListedLocation == 0)
                        {
                            break;
                        }

                        bResult = _wcsnicmp(fullPathName, szWhiteListedLocation, wcslen(szWhiteListedLocation)) ? 0 : 1;
                        if (bResult)
                        {
                            break;
                        }

                        LocalFree(szWhiteListedLocation);
                        szWhiteListedLocation = 0;
                    }
                }
            }
        }
    }


    LocalFree(szWhiteListedLocation);
    LocalFree(fullPathName);
    return bResult;
}
