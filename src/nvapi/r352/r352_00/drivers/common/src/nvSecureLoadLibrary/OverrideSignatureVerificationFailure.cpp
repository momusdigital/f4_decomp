#include <string.h>

struct HINSTANCE;
struct HKEY;

// The "0x00000000" + newline template the error code is written into
struct ErrorText {
    wchar_t sz[12];
};

struct GUID {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

typedef long (__stdcall* LocalRegOpenKeyExW)(HKEY* hKey, const wchar_t* lpSubKey, unsigned long ulOptions, unsigned long samDesired,
    HKEY** phkResult);
typedef long (__stdcall* LocalRegEnumValueW)(HKEY* hKey, unsigned long dwIndex, wchar_t* lpValueName, unsigned long* lpcchValueName,
    unsigned long* lpReserved, unsigned long* lpType, unsigned char* lpData, unsigned long* lpcbData);
typedef long (__stdcall* LocalRegCloseKey)(HKEY* hKey);
typedef int (__stdcall* LocalStringFromGUID2)(const GUID* rguid, wchar_t* lpsz, int cchMax);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringW(const wchar_t* lpOutputString);
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE* hModule, const char* lpProcName);
extern "C" HINSTANCE* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

extern const ErrorText OverrideSignatureVerificationFailure_data;   // the error text template
extern int bCheckRegistryForSignatureOverride;   // 1 until the registry override has been looked up
extern int bDebugBreakOnSignatureVerificationFailures;   // 1: break into an attached debugger when a signature check fails
extern int bSignatureOverride;   // the cached registry override
extern HINSTANCE* hModAdvapi32;   // Advapi32.dll
extern LocalRegOpenKeyExW pfnRegOpenKeyExW;
extern LocalRegEnumValueW pfnRegEnumValueW;
extern LocalRegCloseKey pfnRegCloseKey;
extern HINSTANCE* hModOle32;   // Ole32.dll
extern LocalStringFromGUID2 pfnStringFromGUID2;

// src: reasoned name (nvapi secure-load helpers: reports a failed signature check; returns 1 when the registry overrides it)
int OverrideSignatureVerificationFailure(const wchar_t* fileName, unsigned long verificationError)
{
    int bOverrideThisSignature = bSignatureOverride;
    ErrorText errorStr = OverrideSignatureVerificationFailure_data;
    int i;

    OutputDebugStringW(L"*** WARNING - PE SIGNATURE VERIFICATION FAILED !!!\n*** Filename: ");
    OutputDebugStringW(fileName);
    OutputDebugStringW(L"\n*** Error: ");

    for (i = 0; i < 8; i++)
    {
        errorStr.sz[i + 2] = (wchar_t)((verificationError >> ((7 - i) * 4)) & 0xf);
        errorStr.sz[i + 2] += (errorStr.sz[i + 2] < 10) ? 0x30 : 0x37;
    }

    OutputDebugStringW(errorStr.sz);

    if (!bOverrideThisSignature && bCheckRegistryForSignatureOverride)
    {
        unsigned short dwRegOpenKeyFlags[] = { 0x100, 0x200, 0 };   // KEY_WOW64_64KEY, KEY_WOW64_32KEY
        GUID overrideRegValueGuid = { 0x41fcc608, 0x8496, 0x4def, { 0xb4, 0x3e, 0x7d, 0x9b, 0xd6, 0x75, 0xa6, 0xff } };
        wchar_t overrideRegValueName[39];

        bCheckRegistryForSignatureOverride = 0;

        if (hModAdvapi32 == 0)
        {
            hModAdvapi32 = nvLoadSystemLibraryExW(L"Advapi32.dll", 0);
            if (hModAdvapi32 != 0)
            {
                pfnRegOpenKeyExW = (LocalRegOpenKeyExW)GetProcAddress(hModAdvapi32, "RegOpenKeyExW");
                pfnRegEnumValueW = (LocalRegEnumValueW)GetProcAddress(hModAdvapi32, "RegEnumValueW");
                pfnRegCloseKey = (LocalRegCloseKey)GetProcAddress(hModAdvapi32, "RegCloseKey");
            }
        }

        if (!pfnRegOpenKeyExW || !pfnRegEnumValueW || !pfnRegCloseKey)
        {
            return 0;
        }

        if (hModOle32 == 0)
        {
            hModOle32 = nvLoadSystemLibraryExW(L"Ole32.dll", 0);
            if (hModOle32 != 0)
            {
                pfnStringFromGUID2 = (LocalStringFromGUID2)GetProcAddress(hModOle32, "StringFromGUID2");
            }
        }

        if (!pfnStringFromGUID2)
        {
            return 0;
        }

        memset(overrideRegValueName, 0, sizeof(overrideRegValueName));
        if (pfnStringFromGUID2(&overrideRegValueGuid, overrideRegValueName, sizeof(overrideRegValueName) / sizeof(overrideRegValueName[0])) != sizeof(overrideRegValueName) / sizeof(overrideRegValueName[0]))
        {
            return 0;
        }

        for (i = 0; !bOverrideThisSignature && dwRegOpenKeyFlags[i]; i++)
        {
            HKEY* hKey = 0;
            long lResult = pfnRegOpenKeyExW((HKEY*)(long long)(long)0x80000002, L"SOFTWARE\\NVIDIA Corporation\\Global", 0,
                                         dwRegOpenKeyFlags[i] | 0x20019, &hKey);
            if (lResult == 0)
            {
                unsigned long dwIndex = 0;
                unsigned long dwIgnore = 0;

                do
                {
                    unsigned long regValueNameChars = 0x80;
                    unsigned long regValueDataSize = 4;
                    wchar_t regValueName[128];
                    unsigned long regValueData;

                    memset(regValueName, 0, sizeof(regValueName));
                    lResult = pfnRegEnumValueW(hKey, dwIndex++, regValueName, &regValueNameChars, 0, 0, (unsigned char*)&regValueData, &regValueDataSize);
                    if (lResult == 0 && wcslen(overrideRegValueName) == regValueNameChars && wcscmp(overrideRegValueName, regValueName) == 0)
                    {
                        dwIgnore |= regValueData ? 1 : 0;
                    }
                } while (lResult != 0x103);   // ERROR_NO_MORE_ITEMS

                pfnRegCloseKey(hKey);
                bSignatureOverride = dwIgnore ? 1 : 0;
                bOverrideThisSignature = bSignatureOverride;
            }
        }
    }

    if (!bOverrideThisSignature && bDebugBreakOnSignatureVerificationFailures && IsDebuggerPresent())
    {
        __debugbreak();
    }

    if (bOverrideThisSignature || bSignatureOverride)
    {
        OutputDebugStringW(L"*** Signature override detected...\n");
        verificationError = 0;
        SetLastError(verificationError);
        return 1;
    }

    SetLastError(verificationError);
    return 0;
}
