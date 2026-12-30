// Functions of bsgraphics/win32/directxtex/DirectXTexDDS in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141d388e0  bsgraphics/win32/directxtex/DirectXTexDDS.cpp:1162
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), GetMetadataFromDDSFile
// in DirectXTexDDS.cpp: reads the DDS header from a file and decodes its metadata.

typedef void* HANDLE;

union LARGE_INTEGER
{
    struct
    {
        uint32_t LowPart;
        int32_t  HighPart;
    };
    int64_t QuadPart;
};

struct FILE_STANDARD_INFO
{
    LARGE_INTEGER AllocationSize;
    LARGE_INTEGER EndOfFile;
    uint32_t      NumberOfLinks;
    uint8_t       DeletePending;
    uint8_t       Directory;
};

extern "C" __declspec(dllimport) HANDLE __stdcall CreateFileW(const wchar_t* name, uint32_t access,
    uint32_t share, void* security, uint32_t creation, uint32_t flags, HANDLE templateFile);
extern "C" __declspec(dllimport) int __stdcall GetFileInformationByHandleEx(HANDLE file, int infoClass,
    void* info, uint32_t size);
extern "C" __declspec(dllimport) int __stdcall ReadFile(HANDLE file, void* buffer, uint32_t toRead,
    uint32_t* read, void* overlapped);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall CloseHandle(HANDLE object);

struct TexMetadata;

// _DecodeDDSHeader
long DirectX_DecodeDDSHeader(const void* source, uint64_t size, uint32_t flags, TexMetadata* metadata, uint32_t* convFlags);

static inline long HResultFromWin32(uint32_t error)
{
    return (long)error <= 0 ? (long)error : (long)((error & 0x0000FFFF) | 0x80070000);
}

static inline HANDLE SafeHandle(HANDLE h)
{
    return (h == (HANDLE)-1) ? 0 : h;
}

class ScopedHandle
{
public:
    explicit ScopedHandle(HANDLE handle) : _handle(handle) {}
    ~ScopedHandle() { if (_handle) CloseHandle(_handle); }

    HANDLE get() const { return _handle; }
    bool operator!() const { return _handle == 0; }

private:
    HANDLE _handle;
};

long DirectX_GetMetadataFromDDSFile(const wchar_t* szFile, unsigned long flags, TexMetadata* metadata)
{
    if (!szFile)
        return 0x80070057; // E_INVALIDARG

    ScopedHandle hFile(SafeHandle(CreateFileW(szFile, 0x80000000 /* GENERIC_READ */, 1 /* FILE_SHARE_READ */, 0,
        3 /* OPEN_EXISTING */, 0x08000000 /* FILE_FLAG_SEQUENTIAL_SCAN */, 0)));
    if (!hFile)
        return HResultFromWin32(GetLastError());

    // Get the file size
    LARGE_INTEGER fileSize;
    fileSize.QuadPart = 0;

    FILE_STANDARD_INFO fileInfo;
    if (!GetFileInformationByHandleEx(hFile.get(), 1 /* FileStandardInfo */, &fileInfo, sizeof(fileInfo)))
        return HResultFromWin32(GetLastError());
    fileSize = fileInfo.EndOfFile;

    // File is too big for 32-bit allocation, so reject read
    if (fileSize.HighPart > 0)
        return HResultFromWin32(223); // ERROR_FILE_TOO_LARGE

    // Need at least enough data to fill the standard header and magic number to be a valid DDS
    if (fileSize.LowPart < (124 + sizeof(uint32_t)))
        return 0x80004005; // E_FAIL

    // Read the header in (including extended header if present)
    const size_t MAX_HEADER_SIZE = sizeof(uint32_t) + 124 + 20;
    uint8_t header[MAX_HEADER_SIZE];

    uint32_t bytesRead = 0;
    if (!ReadFile(hFile.get(), header, MAX_HEADER_SIZE, &bytesRead, 0))
        return HResultFromWin32(GetLastError());

    return DirectX_DecodeDDSHeader(header, bytesRead, flags, metadata, 0);
}
