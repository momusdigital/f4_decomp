#define BSSIMPLELIST_SPECIAL_MEMBERS
#include "f4_common.h"
#include <windows.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"

// src: PC_PDB_2019 0x141b67cc0 (function name, parameter names and the local)
// src: PDB 1.10.155 (class, struct, member, method and parameter names and layouts of the stand-in types)

// src: PDB 1.10.155 (the game's global new over its memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (class and its member)
class FileFinder
{
public:
    static unsigned int PlatformBuildFileList(const char* apSearchName, const char* apBaseFilename, BSSimpleList<const char*>* apFileList);
};

// src: PC_PDB_2019 0x141b67cc0
unsigned int FileFinder::PlatformBuildFileList(const char* apSearchName, const char* apBaseFilename, BSSimpleList<const char*>* apFileList)
{
    unsigned int fileCount = 0;
    WIN32_FIND_DATAA fileData;
    HANDLE searchHandle = FindFirstFileA(apSearchName, &fileData);
    if (searchHandle != INVALID_HANDLE_VALUE)
    {
        size_t prefixLength = strlen(apBaseFilename);
        const char* baseSeparator = strrchr(apBaseFilename, '\\');
        if (baseSeparator)
            prefixLength -= strlen(baseSeparator + 1);

        do
        {
            size_t pathSize = prefixLength + 1 + strlen(fileData.cFileName);
            char* path = static_cast<char*>(MemoryManager::Instance().Allocate(pathSize, 0, false));
            memcpy(path, apBaseFilename, prefixLength);
            path[prefixLength] = '\0';
            char* separator = strrchr(path, '\\');
            if (separator)
            {
                ++separator;
                strcpy_s(separator, pathSize + (path - separator), fileData.cFileName);
                apFileList->AddHead(path, 0, 0);
                ++fileCount;
            }
        } while (FindNextFileA(searchHandle, &fileData));
        FindClose(searchHandle);
    }
    return fileCount;
}
