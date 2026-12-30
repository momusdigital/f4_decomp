#define BSSIMPLELIST_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <new>

// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

extern "C" bool ArchiveManager_bUseArchives;
extern "C" bool ArchiveManager_bInvalidateOlderFiles;

enum ARCHIVE_TYPE : int;

class ArchiveManager
{
public:
    static bool FindFile(const char* apName, ARCHIVE_TYPE aeType);
};

class FileFinder
{
public:
    static BSSimpleList<const char*>* BuildSingleFileList(
        const char* apSearchName, const char* apBaseFilename,
        unsigned int aiArchiveType, BSSimpleList<const char*>* apFileList);

protected:
    static bool PlatformFindSingleFile(const char* apName);
};

// src: PC_PDB_2019 0x141b4fda0 (BSSimpleList<const char*>::~BSSimpleList)
extern "C" void BSSimpleList_char_dtor_FileFinder(BSSimpleList<const char*>* apFileList);

// src: PC_PDB_2019 0x141b4f390
BSSimpleList<const char*>* FileFinder::BuildSingleFileList(
    const char* apSearchName, const char* apBaseFilename,
    unsigned int aiArchiveType, BSSimpleList<const char*>* apFileList)
{
    typedef BSSimpleList<const char*> FileList;
    if (!apFileList)
        apFileList = new FileList(nullptr);

    if (((!ArchiveManager_bUseArchives || ArchiveManager_bInvalidateOlderFiles) && PlatformFindSingleFile(apSearchName)) ||
        ArchiveManager::FindFile(apSearchName, static_cast<ARCHIVE_TYPE>(aiArchiveType)))
    {
        const char* fullPath = nullptr;
        size_t baseLength = strlen(apBaseFilename);
        const char* baseSeparator = strrchr(apBaseFilename, '\\');
        const char* searchSeparator = strrchr(apSearchName, '\\');
        if (baseSeparator && searchSeparator)
        {
            size_t pathLength = baseLength - strlen(baseSeparator + 1);
            const char* fileName = searchSeparator + 1;
            size_t fileNameLength = static_cast<size_t>(-1);
            do
            {
                ++fileNameLength;
            } while (fileName[fileNameLength]);
            size_t bufferSize = pathLength + fileNameLength + 1;
            char* buffer = new char[bufferSize];
            memcpy(buffer, apBaseFilename, pathLength);
            buffer[pathLength] = '\0';
            strcat_s(buffer, bufferSize, fileName);
            fullPath = buffer;
        }
        apFileList->AddHead(fullPath, nullptr, nullptr);
    }

    if (!apFileList->m_pkNext && !apFileList->m_item)
    {
        BSSimpleList_char_dtor_FileFinder(apFileList);
        MemoryManager::Instance().Deallocate(apFileList, false);
        return nullptr;
    }
    return apFileList;
}
