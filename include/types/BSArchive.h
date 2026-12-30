// BSArchive: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSArchiveHeader.h"

class BSDirectoryEntry;
class BSFileEntry;

class BSArchive : public BSArchiveHeader
{
public:
    bool QCompressed() const;
    bool IsFileEntryInArchive(BSFileEntry *) const;

    BSDirectoryEntry *pDirectories;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QRetainDirectoryNames() const;
    bool QRetainFileNames() const;
    bool QRetainFileNameOffsets() const;
    bool QRetainStringsDuringStartup() const;
};   // 0x30
