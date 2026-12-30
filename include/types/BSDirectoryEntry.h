// BSDirectoryEntry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSHash.h"

class BSFileEntry;

class BSDirectoryEntry : public BSHash
{
public:
    unsigned int uiFiles;   // 0x8
    BSFileEntry *pFiles;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsFileEntryInDirectory(BSFileEntry *) const;
};   // 0x18
