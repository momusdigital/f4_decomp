#include <stddef.h>

struct HINSTANCE;

struct _CRYPTOAPI_BLOB {
    unsigned long cbData;
    unsigned char* pbData;
};

struct CRYPT_ALGORITHM_IDENTIFIER {
    char* pszObjId;
    _CRYPTOAPI_BLOB Parameters;
};

struct CRYPT_BIT_BLOB {
    unsigned long cbData;
    unsigned char* pbData;
    unsigned long cUnusedBits;
};

struct CERT_PUBLIC_KEY_INFO {
    CRYPT_ALGORITHM_IDENTIFIER Algorithm;
    CRYPT_BIT_BLOB PublicKey;
};

struct FILETIME {
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};

struct CERT_INFO {
    unsigned long dwVersion;
    _CRYPTOAPI_BLOB SerialNumber;
    CRYPT_ALGORITHM_IDENTIFIER SignatureAlgorithm;
    _CRYPTOAPI_BLOB Issuer;
    FILETIME NotBefore;
    FILETIME NotAfter;
    _CRYPTOAPI_BLOB Subject;
    CERT_PUBLIC_KEY_INFO SubjectPublicKeyInfo;
    CRYPT_BIT_BLOB IssuerUniqueId;
    CRYPT_BIT_BLOB SubjectUniqueId;
    unsigned long cExtension;
    void* rgExtension;
};

// The leading members of CMSG_SIGNER_INFO
struct _CMSG_SIGNER_INFO {
    unsigned long dwVersion;
    _CRYPTOAPI_BLOB Issuer;
    _CRYPTOAPI_BLOB SerialNumber;
};

struct CERT_CONTEXT;

typedef int (__stdcall* LocalCryptMsgClose)(void* hCryptMsg);
typedef int (__stdcall* LocalCertCloseStore)(void* hCertStore, unsigned long dwFlags);
typedef int (__stdcall* LocalCertFreeCertificateContext)(const CERT_CONTEXT* pCertContext);
typedef const CERT_CONTEXT* (__stdcall* LocalCertFindCertificateInStore)(void* hCertStore, unsigned long dwCertEncodingType,
    unsigned long dwFindFlags, unsigned long dwFindType, const void* pvFindPara, const CERT_CONTEXT* pPrevCertContext);
typedef int (__stdcall* LocalCryptMsgGetParam)(void* hCryptMsg, unsigned long dwParamType, unsigned long dwIndex, void* pvData, unsigned long* pcbData);
typedef int (__stdcall* LocalCryptQueryObject)(unsigned long dwObjectType, const void* pvObject, unsigned long dwExpectedContentTypeFlags,
    unsigned long dwExpectedFormatTypeFlags, unsigned long dwFlags, unsigned long* pdwMsgAndCertEncodingType, unsigned long* pdwContentType,
    unsigned long* pdwFormatType, void** phCertStore, void** phMsg, const void** ppvContext);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE* hModule, const char* lpProcName);
extern "C" HINSTANCE* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

int FileExists(const wchar_t* pszFileName);
// Checks the signer certificate (uses CertGetNameStringA / CryptDecodeObject)
unsigned long IsPeNvidiaSigned(const CERT_CONTEXT* pCertContext);
// Gets the timestamp counter-signer of a signer (LocalAlloc'd)
int GetTimeStampSignerInfo(_CMSG_SIGNER_INFO* pInfo, _CMSG_SIGNER_INFO** ppCounterSignerInfo);

extern const wchar_t nvVerifyFileSignatureW_data[];   // the crypt32 module name
extern HINSTANCE* hModCrypt32;
extern LocalCryptMsgClose pfnCryptMsgClose;
extern LocalCertCloseStore pfnCertCloseStore;
extern LocalCertFreeCertificateContext pfnCertFreeCertificateContext;
extern LocalCertFindCertificateInStore pfnCertFindCertificateInStore;
extern LocalCryptMsgGetParam pfnCryptMsgGetParam;
extern LocalCryptQueryObject pfnCryptQueryObject;
extern void* pfnCertGetNameStringA;   // CertGetNameStringA
extern void* pfnCryptDecodeObject;   // CryptDecodeObject

// src: PC_PDB_2019 0x14296d3e0 (verifies the Authenticode signature of a file and its timestamp signer)
extern "C" int __cdecl nvVerifyFileSignatureW(const wchar_t* fileName, unsigned long* pSignedByNvidia)
{
    void* hFile = 0;
    void* hStore = 0;
    void* hMsg = 0;
    _CMSG_SIGNER_INFO* pSignerInfo = 0;
    const CERT_CONTEXT* pCertContext = 0;
    _CMSG_SIGNER_INFO* pCounterSignerInfo = 0;
    int bResult = 0;
    unsigned long dwEncoding;
    unsigned long dwContentType;
    unsigned long dwFormatType;
    unsigned long dwSignerInfo;
    CERT_INFO CertInfo;

    SetLastError(0);

    if (!FileExists(fileName))
    {
        SetLastError(0x7e);
    }
    else
    {
        if (hModCrypt32 == 0)
        {
            hModCrypt32 = nvLoadSystemLibraryExW(nvVerifyFileSignatureW_data, 0);
            if (hModCrypt32 != 0)
            {
                pfnCryptMsgClose = (LocalCryptMsgClose)GetProcAddress(hModCrypt32, "CryptMsgClose");
                pfnCertCloseStore = (LocalCertCloseStore)GetProcAddress(hModCrypt32, "CertCloseStore");
                pfnCertFreeCertificateContext = (LocalCertFreeCertificateContext)GetProcAddress(hModCrypt32, "CertFreeCertificateContext");
                pfnCertFindCertificateInStore = (LocalCertFindCertificateInStore)GetProcAddress(hModCrypt32, "CertFindCertificateInStore");
                pfnCryptMsgGetParam = (LocalCryptMsgGetParam)GetProcAddress(hModCrypt32, "CryptMsgGetParam");
                pfnCryptQueryObject = (LocalCryptQueryObject)GetProcAddress(hModCrypt32, "CryptQueryObject");
                pfnCertGetNameStringA = GetProcAddress(hModCrypt32, "CertGetNameStringA");
                pfnCryptDecodeObject = GetProcAddress(hModCrypt32, "CryptDecodeObject");
            }
        }

        if (!pfnCryptMsgClose || !pfnCertCloseStore || !pfnCertFreeCertificateContext || !pfnCertFindCertificateInStore ||
            !pfnCryptMsgGetParam || !pfnCryptQueryObject || !pfnCertGetNameStringA || !pfnCryptDecodeObject)
        {
            return 0;
        }

        // The signed message embedded in the file
        bResult = pfnCryptQueryObject(1, fileName, 0x400, 2, 0, &dwEncoding, &dwContentType, &dwFormatType, &hStore, &hMsg, 0);
        if (!bResult)
        {
            unsigned long dwLastError = GetLastError();
        }
        else
        {
            bResult = pfnCryptMsgGetParam(hMsg, 6, 0, 0, &dwSignerInfo);
            if (!bResult)
            {
                unsigned long dwLastError = GetLastError();
            }
            else
            {
                pSignerInfo = (_CMSG_SIGNER_INFO*)LocalAlloc(0x40, dwSignerInfo);
                if (!pSignerInfo)
                {
                    unsigned long dwLastError = GetLastError();
                }
                else
                {
                    bResult = pfnCryptMsgGetParam(hMsg, 6, 0, pSignerInfo, &dwSignerInfo);
                    if (!bResult)
                    {
                        unsigned long dwLastError = GetLastError();
                    }
                    else
                    {
                        // The signer's certificate
                        CertInfo.Issuer = pSignerInfo->Issuer;
                        CertInfo.SerialNumber = pSignerInfo->SerialNumber;
                        pCertContext = pfnCertFindCertificateInStore(hStore, 0x10001, 0, 0xb0000, &CertInfo, 0);
                        if (!pCertContext)
                        {
                            unsigned long dwLastError = GetLastError();
                        }
                        else
                        {
                            unsigned long dwSignerError;
                            if (pSignedByNvidia && (*pSignedByNvidia = IsPeNvidiaSigned(pCertContext), (dwSignerError = GetLastError()) != 0))
                            {
                                // the signer check failed
                            }
                            else if (!GetTimeStampSignerInfo(pSignerInfo, &pCounterSignerInfo))
                            {
                                // no timestamp signer
                            }
                            else
                            {
                                // The timestamp signer's certificate
                                CertInfo.Issuer = pCounterSignerInfo->Issuer;
                                CertInfo.SerialNumber = pCounterSignerInfo->SerialNumber;
                                pCertContext = pfnCertFindCertificateInStore(hStore, 0x10001, 0, 0xb0000, &CertInfo, 0);
                                if (!pCertContext)
                                {
                                    unsigned long dwLastError = GetLastError();
                                }
                                else
                                {
                                    bResult = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    LocalFree(pSignerInfo);
    LocalFree(pCounterSignerInfo);

    if (pCertContext)
    {
        pfnCertFreeCertificateContext(pCertContext);
    }

    if (hStore)
    {
        pfnCertCloseStore(hStore, 0);
    }

    if (hMsg)
    {
        pfnCryptMsgClose(hMsg);
    }

    return bResult;
}
