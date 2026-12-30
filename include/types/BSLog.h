// BSLog: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "shared/BSSystemFile.h"

class BSFixedString;

class BSLog
{
public:
    void CycleLog();
    bool WriteEntry(const char *, bool);
    static void MakeLogPath(const char *, BSFixedString &);
    static void MakeLogFilename(const char *, const char *, unsigned int, BSFixedString &);
    bool WriteData(char *, unsigned int, bool);
    bool FlushBufferToFile(unsigned int, bool);
    unsigned int GetBufferFreeSpace() const;

    BSFixedString sLogName;   // 0x0
    BSFixedString sLogPath;   // 0x8
    bool bAddTimestamps;   // 0x10
    unsigned int uiLogsToKeep;   // 0x14
    BSSpinLock kBufferLock;   // 0x18
    char *pBuffer;   // 0x20
    const unsigned int uiBufferSizeC;   // 0x28
    char *pWritePos;   // 0x30
    char *pReadPos;   // 0x38
    bool bFolderExists;   // 0x40
    bool bFileOpen;   // 0x41
    BSSystemFile kLog;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool FlushBuffer(unsigned int, bool);
};   // 0x58
