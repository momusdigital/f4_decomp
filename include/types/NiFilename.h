// NiFilename: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiFilename
{
public:
    bool GetFullPath(char *, unsigned int) const;
    bool Makepath(char *, unsigned __int64) const;

    char m_acDir[256];   // 0x0
    char m_acDrive[3];   // 0x100
    char m_acExt[256];   // 0x103
    char m_acFname[256];   // 0x203
    char m_acSubDir[256];   // 0x303

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Splitpath(const char *);
};   // 0x403
