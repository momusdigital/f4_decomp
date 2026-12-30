// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

// The Windows CryptoAPI structures this function reads (their public layout, x64)
struct _CRYPTOAPI_BLOB
{
    unsigned long cbData;
    unsigned char* pbData;
};

struct _CRYPT_ALGORITHM_IDENTIFIER
{
    char* pszObjId;
    _CRYPTOAPI_BLOB Parameters;
};

struct _CRYPT_ATTRIBUTE
{
    char* pszObjId;
    unsigned long cValue;
    _CRYPTOAPI_BLOB* rgValue;
};

struct _CRYPT_ATTRIBUTES
{
    unsigned long cAttr;
    _CRYPT_ATTRIBUTE* rgAttr;
};

struct _CMSG_SIGNER_INFO
{
    unsigned long dwVersion;
    _CRYPTOAPI_BLOB Issuer;
    _CRYPTOAPI_BLOB SerialNumber;
    _CRYPT_ALGORITHM_IDENTIFIER HashAlgorithm;
    _CRYPT_ALGORITHM_IDENTIFIER HashEncryptionAlgorithm;
    _CRYPTOAPI_BLOB EncryptedHash;
    _CRYPT_ATTRIBUTES AuthAttrs;
    _CRYPT_ATTRIBUTES UnauthAttrs;
};

typedef int (__stdcall* CryptDecodeObjectFunc)(unsigned long certEncodingType, const char* structType,
                                               const unsigned char* encoded, unsigned long encodedSize,
                                               unsigned long flags, void* structInfo, unsigned long* structInfoSize);

extern "C" __declspec(dllimport) int __stdcall lstrcmpA(const char* string1, const char* string2);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int flags, unsigned __int64 bytes);

extern CryptDecodeObjectFunc pfnCryptDecodeObject;   // Crypt32's CryptDecodeObject, looked up by this unit

// GetTimeStampSignerInfo (src: PC_PDB_2019 0x14296de20, function, parameter and local names): file-static in the
// original; the shared map does not name it, so it is defined under its placeholder with external linkage (RULING 27.1)
int GetTimeStampSignerInfo(_CMSG_SIGNER_INFO* pSignerInfo, _CMSG_SIGNER_INFO** pCounterSignerInfo)
{
    int bResult;
    int bReturn = 0;
    unsigned long n;
    unsigned long dwSize;
    *pCounterSignerInfo = 0;
    // the counter-signature (the timestamp's signer) is the unauthenticated attribute szOID_RSA_counterSign; it is
    // decoded as a PKCS7_SIGNER_INFO (500) with X509_ASN_ENCODING | PKCS_7_ASN_ENCODING (0x10001)
    for (n = 0; n < pSignerInfo->UnauthAttrs.cAttr && !bReturn; n++)
    {
        if (lstrcmpA(pSignerInfo->UnauthAttrs.rgAttr[n].pszObjId, "1.2.840.113549.1.9.6") != 0)
            continue;
        bResult = pfnCryptDecodeObject(0x10001, (const char*)500, pSignerInfo->UnauthAttrs.rgAttr[n].rgValue[0].pbData,
                                pSignerInfo->UnauthAttrs.rgAttr[n].rgValue[0].cbData, 0, 0, &dwSize);
        if (!bResult)
        {
            unsigned long dwError = GetLastError();
            break;
        }
        *pCounterSignerInfo = (_CMSG_SIGNER_INFO*)LocalAlloc(0x40, dwSize);
        if (*pCounterSignerInfo == 0)
        {
            unsigned long dwError = GetLastError();
            break;
        }
        bResult = pfnCryptDecodeObject(0x10001, (const char*)500, pSignerInfo->UnauthAttrs.rgAttr[n].rgValue[0].pbData,
                                pSignerInfo->UnauthAttrs.rgAttr[n].rgValue[0].cbData, 0, *pCounterSignerInfo,
                                &dwSize);
        if (!bResult)
        {
            unsigned long dwError = GetLastError();
            break;
        }
        bReturn = 1;
    }
    return bReturn;
}
