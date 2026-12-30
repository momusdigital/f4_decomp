// NiSearchPath: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiSearchPath
{
public:
    virtual ~NiSearchPath();
    virtual void Reset();
    virtual bool GetNextSearchPath(char *, unsigned int);

    unsigned int m_uiNextPath;   // 0x8
    char m_acFilePath[260];   // 0xc
    char m_acReferencePath[260];   // 0x110

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetFilePath(const char *);
    void SetReferencePath(const char *);
};   // 0x218
