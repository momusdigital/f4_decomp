#include "f4_common.h"
#include <windows.h>

// src: PC_PDB_2019 0x14296d950
BOOL FileExists(const wchar_t* szFileName) {
    DWORD fileAttributes = GetFileAttributesW(szFileName);
    DWORD nonFileAttributes = FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_DEVICE;
    return fileAttributes != INVALID_FILE_ATTRIBUTES && (fileAttributes & nonFileAttributes) == 0;
}
