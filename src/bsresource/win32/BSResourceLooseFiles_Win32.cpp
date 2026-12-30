// Functions of bsresource/win32/BSResourceLooseFiles_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x141b8f500  bsresource/win32/BSResourceLooseFiles_Win32.cpp:56
namespace ns_BSResource_LooseFileLocation_GetLocationFreeSpace {
extern "C" void* BSFixedString_QString(void* self);
extern "C" __declspec(dllimport) int __stdcall GetDiskFreeSpaceExA(const char* path, void* freeBytesAvailable, void* totalBytes, void* totalFreeBytes);

extern "C" bool BSResource_LooseFileLocation_GetLocationFreeSpace(void* self, uint64_t* arFreeSpace)
{
    void* path = BSFixedString_QString(reinterpret_cast<uint8_t*>(self) + 0x10);
    uint64_t freeBytesAvailable;
    int result = GetDiskFreeSpaceExA(static_cast<const char*>(path), &freeBytesAvailable, nullptr, nullptr);
    if (result != 0) {
        *arFreeSpace = freeBytesAvailable;
        return true;
    }
    return false;
}
}   // namespace ns_BSResource_LooseFileLocation_GetLocationFreeSpace

// @f4 0x141b8f550  bsresource/win32/BSResourceLooseFiles_Win32.cpp:21
namespace ns_BSResource_LooseFileLocation_FileExists {
extern "C" __declspec(dllimport) int __stdcall GetFileAttributesExA(const char* name, int infoLevel, void* info);

struct WIN32_FILE_ATTRIBUTE_DATA {
    uint32_t dwFileAttributes;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t nFileSizeLow;
    uint32_t nFileSizeHigh;
};

extern "C" bool BSResource_LooseFileLocation_FileExists(const char* apCanonicalFullPath, uint32_t* auiTotalSize)
{
    WIN32_FILE_ATTRIBUTE_DATA attr;
    if (GetFileAttributesExA(apCanonicalFullPath, 0, &attr) != 0) {
        if ((attr.dwFileAttributes & 0x10U) == 0) {
            *auiTotalSize = attr.nFileSizeLow;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSResource_LooseFileLocation_FileExists

// @f4 0x141b8f590  bsresource/win32/BSResourceLooseFiles_Win32.cpp:39
bool BSResource_LooseFileLocation_DirectoryExists(LPCSTR fileName)
{
    WIN32_FILE_ATTRIBUTE_DATA data;
    bool isDirectory = false;
    if (GetFileAttributesExA(fileName, GetFileExInfoStandard, &data))
    {
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            isDirectory = true;
    }
    return isDirectory;
}
