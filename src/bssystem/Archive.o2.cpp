// Functions of bssystem/Archive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPointer.h"

// @f4 0x141b5aaa0  bssystem/Archive.cpp:623

class BSFile
{
public:
    virtual ~BSFile();

    void* FileMembers[53];
};

class Archive : public BSFile, public NiRefObject
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex)
    {
        return static_cast<T*>(data)[auiIndex];
    }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
};

extern BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>* ArchiveManager_pArchiveList;
extern NiPointer<Archive> ArchiveManager_spLastArchive;
extern NiPointer<Archive> ArchiveManager_spMasterArchives[2][9];

class ArchiveManager
{
public:
    static bool RemoveArchive(Archive* apArchive);
};

// src: PC_PDB_2019 0x141b5aaa0
bool ArchiveManager::RemoveArchive(Archive* apArchive)
{
    if (!ArchiveManager_pArchiveList || !apArchive)
        return false;

    unsigned int uiIndex = static_cast<unsigned int>(-1);
    unsigned int uiSize = ArchiveManager_pArchiveList->size;
    for (unsigned int i = 0; i < uiSize && uiIndex == static_cast<unsigned int>(-1); ++i)
    {
        if ((*ArchiveManager_pArchiveList)[i] == apArchive)
            uiIndex = i;
    }

    if (uiIndex != static_cast<unsigned int>(-1))
    {
        ArchiveManager_pArchiveList->Remove(uiIndex, 1);
    }

    for (unsigned int i = 0; i < 9; ++i)
    {
        if (ArchiveManager_spMasterArchives[0][i] == apArchive)
            ArchiveManager_spMasterArchives[0][i] = 0;
        if (ArchiveManager_spMasterArchives[1][i] == apArchive)
            ArchiveManager_spMasterArchives[1][i] = 0;
    }

    if (ArchiveManager_spLastArchive == apArchive)
        ArchiveManager_spLastArchive = 0;

    return true;
}
