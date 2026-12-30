// Functions of bsresource/win32/BSResourceCacheDrive_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x141b8f5f0  bsresource/win32/BSResourceCacheDrive_Win32.cpp:30
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_FlushCache()
{
}

// @f4 0x141b8f600  bsresource/win32/BSResourceCacheDrive_Win32.cpp:34
namespace ns_BSResource_CacheDrive_Task_InfoEqual {
namespace BSResource
{
struct Info
{
    uint8_t ModifyTime[8];
    uint8_t CreateTime[8];
    uint64_t uiFileSize;
};

namespace CacheDrive
{
class Task
{
public:
    static bool InfoEqual(const Info& arLhs, const Info& arRhs);
};
}
}

extern "C" __declspec(dllimport) int __stdcall FileTimeToLocalFileTime(const void* lpFileTime, void* lpLocalFileTime);
extern "C" __declspec(dllimport) int __stdcall FileTimeToSystemTime(const void* lpFileTime, void* lpSystemTime);

struct CacheDriveLocalSystemTime
{
    uint16_t wYear;
    uint16_t wMonth;
    uint16_t wDayOfWeek;
    uint16_t wDay;
    uint16_t wHour;
    uint16_t wMinute;
    uint16_t wSecond;
    uint16_t wMilliseconds;
};

// src: PC_PDB_2019 0x141b8f600
bool BSResource::CacheDrive::Task::InfoEqual(const BSResource::Info& arLhs, const BSResource::Info& arRhs)
{
    const BSResource::Info* rhs = &arRhs;
    uint8_t localTime[8];
    CacheDriveLocalSystemTime lhs;
    CacheDriveLocalSystemTime rhsTime;

    FileTimeToLocalFileTime(&arLhs.ModifyTime, localTime);
    FileTimeToSystemTime(localTime, &lhs);
    FileTimeToLocalFileTime(&rhs->ModifyTime, localTime);
    FileTimeToSystemTime(localTime, &rhsTime);

    if (lhs.wYear == rhsTime.wYear &&
        lhs.wMonth == rhsTime.wMonth &&
        lhs.wDay == rhsTime.wDay &&
        lhs.wHour == rhsTime.wHour &&
        lhs.wMinute == rhsTime.wMinute)
    {
        return true;
    }
    return false;
}
}   // namespace ns_BSResource_CacheDrive_Task_InfoEqual

// @f4 0x141b8f6a0  bsresource/win32/BSResourceCacheDrive_Win32.cpp:15
// Always false (a trivial override).
bool BSResource_CacheDrive_SetupDrive()
{
    return false;
}

// @f4 0x141b8f6b0  bsresource/win32/BSResourceCacheDrive_Win32.cpp:21
// Always false (a trivial override).
bool BSResource_CacheDrive_GetShouldValidate()
{
    return false;
}

// @f4 0x141b8f6c0  bsresource/win32/BSResourceCacheDrive_Win32.cpp:26
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_PostValidate()
{
}
