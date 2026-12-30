// BGSSaveLoadFile: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSFile;

class BGSSaveLoadFile
{
public:
    unsigned __int64 Read(void *, unsigned __int64);
    unsigned __int64 Write(const void *, unsigned __int64);
    bool Open();
    unsigned int GetFilePosition();
    static BGSSaveLoadFile *CreateFileA(const char *, bool, unsigned int);
    void SetSaveFileName(const char *);
    const char *GetSaveFileName();

    char pSaveFileName[260];   // 0x0
    BSFile *pFile;   // 0x108
    unsigned int iSimulatedFileSize;   // 0x110
    unsigned int iSimulatedFilePosition;   // 0x114

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetFileSize();
    void SeekSet(int);
    void SeekCurrent(int);
    const char *GetFileName();
};   // 0x118
