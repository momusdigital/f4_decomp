// Functions of bssystem/win32/BSWin32FileUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>
#include "shared/BSSystemFile.h"

// @f4 0x141b67c00  bssystem/win32/BSWin32FileUtils.cpp:17
uint32_t BSTranslateFileError_ulong(unsigned long adwError)
{
    switch (adwError)
    {
    case 0:
        return BSSystemFile::EC_NONE;
    case 2:
        return BSSystemFile::EC_NOT_EXIST;
    case 3:
        return BSSystemFile::EC_INVALID_PATH;
    case 0x13:
        return BSSystemFile::EC_NO_PERMISSION;
    case 0xb7:
        return BSSystemFile::EC_ALREADY_EXISTS;
    default:
        return BSSystemFile::EC_FAILED;
    }
}

// @f4 0x141b67c50  bssystem/win32/BSWin32FileUtils.cpp:47
void BSAddTrailingSlash(char* apPath)
{
    int current = *apPath;
    if (current != 0) {
        int last;
        do {
            ++apPath;
            last = current;
            current = *apPath;
        } while (current != 0);
        if (last == '\\')
            return;
    }
    apPath[0] = '\\';
    apPath[1] = 0;
}
