// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

#include <string.h>

struct HINSTANCE__;
struct HWND__;

typedef long HRESULT;
typedef HRESULT (__stdcall* SHGetFolderPathWFunc)(HWND__* owner, int folder, void* token, unsigned long flags,
                                                  wchar_t* path);
typedef __int64 (__stdcall* FARPROC)();

extern "C" __declspec(dllimport) FARPROC __stdcall GetProcAddress(HINSTANCE__* module, const char* procName);
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int flags, unsigned __int64 bytes);

extern "C" HINSTANCE__* nvLoadSystemLibraryExW(const wchar_t* fileName, unsigned long dwFlags);
extern "C" HRESULT StringCchCopyW(unsigned short* pszDest, unsigned __int64 cchDest, const wchar_t* pszSrc);
extern "C" HRESULT StringCchCatW(unsigned short* pszDest, unsigned __int64 cchDest, const wchar_t* pszSrc);

extern HINSTANCE__* hModShell32;            // Shell32.dll, loaded once
extern SHGetFolderPathWFunc pfnSHGetFolderPath;    // its SHGetFolderPathW, looked up once

// CreateSHFolderFilePath (src: PC_PDB_2019 0x14296ce00, function, parameter and local names): file-static in the
// original; the shared map does not name it, so it is defined under its placeholder with external linkage (RULING 27.1)
unsigned short* CreateSHFolderFilePath(int nFolderId, const wchar_t* szFilePath)
{
    unsigned short* pResult = 0;
    if (szFilePath != 0)
    {
        wchar_t szKnownFolderPath[261];
        HRESULT hGetFolderPathResult;
        memset(szKnownFolderPath, 0, sizeof(szKnownFolderPath));
        if (hModShell32 == 0)
        {
            hModShell32 = nvLoadSystemLibraryExW(L"Shell32.dll", 0);
            if (hModShell32 != 0)
                pfnSHGetFolderPath = (SHGetFolderPathWFunc)GetProcAddress(hModShell32, "SHGetFolderPathW");
        }
        if (pfnSHGetFolderPath == 0)
            return 0;
        // the folder's path (nFolderId is a CSIDL), then a backslash and the file path after it
        hGetFolderPathResult = pfnSHGetFolderPath(0, nFolderId, 0, 0, szKnownFolderPath);
        if (hGetFolderPathResult == 0)
        {
            const unsigned __int64 pResultChars = wcslen(szKnownFolderPath) + wcslen(szFilePath) + 2;
            pResult = (unsigned short*)LocalAlloc(0x40, pResultChars * sizeof(wchar_t));
            if (pResult == 0)
                return 0;
            StringCchCopyW(pResult, pResultChars, szKnownFolderPath);
            StringCchCatW(pResult, pResultChars, L"\\");
            StringCchCatW(pResult, pResultChars, szFilePath);
        }
    }
    return pResult;
}
