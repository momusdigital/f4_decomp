// BSSystemDir: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/_WIN32_FIND_DATAA.h"

class BSSystemDir
{
public:
    int NextEntry(bool &);
    static int MakeDir(const char *);
    static bool MakePartialDirPath(const char *, unsigned __int64);
    static bool MakeEntireDirPath(const char *);

    char DirPath_[260];   // 0x0
    void *Handle_;   // 0x108
    _WIN32_FIND_DATAA FindData_;   // 0x110
    bool bFirstFile;   // 0x250
    int eLastError;   // 0x254
    unsigned __int64 uiEntryPos;   // 0x258

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static char QSeparator();
    int DoOpen(const char *);
    int DoClose();
};   // 0x260
