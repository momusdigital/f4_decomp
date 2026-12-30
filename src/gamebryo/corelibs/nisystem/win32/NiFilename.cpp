// Functions of gamebryo/corelibs/nisystem/win32/NiFilename in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <windows.h>
#include "types/NiFilename.h"

// @f4 0x141b3eea0  gamebryo/corelibs/nisystem/win32/NiFilename.cpp:25
struct PathParts {
    char dir[0x100];
    char drive[3];
    char ext[0x100];
    char fname[0x100];
    char unk303;

    PathParts(const char* path);
};

PathParts::PathParts(const char* path) {
    unk303 = 0;
    _splitpath_s(path, drive, 3, dir, 0x100, fname, 0x100, ext, 0x100);
}

// @f4 0x141b3ef10  gamebryo/corelibs/nisystem/win32/NiFilename.cpp:32
void NiFilename_Makepath(void* a, void* b, uint64_t value);

// Forwards with the value widened.
void NiFilename_GetFullPath(void* a, void* b, uint32_t value)
{
    NiFilename_Makepath(a, b, value);
}

// @f4 0x141b3ef20  gamebryo/corelibs/nisystem/win32/NiFilename.cpp:40
namespace ns_NiFilename_Splitpath {
struct NiFilename
{
    char directory[0x100];
    char drive[3];
    char extension[0x100];
    char filename[0x100];
    void Splitpath(const char* path);
};

void NiFilename::Splitpath(const char* pcStr)
{
    _splitpath_s(pcStr, drive, 3, directory, 0x100, filename, 0x100, extension, 0x100);
}
}   // namespace ns_NiFilename_Splitpath

// @f4 0x141b3ef80  gamebryo/corelibs/nisystem/win32/NiFilename.cpp:53

// src: PC_PDB_2019 0x141b3ef80
bool NiFilename::Makepath(char* apcStr, unsigned __int64 auiStrLen) const
{
    if (!apcStr)
        return false;

    unsigned __int64 uiLen = m_acDrive[0] ? 3 : 1;
    if (m_acDir[0])
    {
        unsigned __int64 uiDirLen = strlen(m_acDir);
        uiLen += uiDirLen;
        char cLast = m_acDir[uiDirLen - 1];
        if (cLast != '\\' && cLast != '/')
            uiLen++;
    }
    if (m_acSubDir[0])
    {
        unsigned __int64 uiSubDirLen = strlen(m_acSubDir);
        uiLen += uiSubDirLen;
        char cLast = m_acSubDir[uiSubDirLen - 1];
        if (cLast != '\\' && cLast != '/')
            uiLen++;
    }
    if (m_acFname[0])
        uiLen += strlen(m_acFname);
    if (m_acExt[0])
    {
        if (m_acExt[0] != '.')
            uiLen++;
        uiLen += strlen(m_acExt);
    }

    if (uiLen > auiStrLen)
        return false;

    apcStr[0] = '\0';
    if (m_acDrive[0])
    {
        apcStr[0] = m_acDrive[0];
        apcStr[1] = ':';
        apcStr[2] = '\0';
    }
    if (m_acDir[0])
    {
        strcat_s(apcStr, auiStrLen, m_acDir);
        unsigned __int64 uiPathLen = strlen(apcStr);
        char cLast = apcStr[uiPathLen - 1];
        if (cLast != '\\' && cLast != '/')
            strcat_s(apcStr, auiStrLen, "\\");
    }
    if (m_acSubDir[0])
    {
        strcat_s(apcStr, auiStrLen, m_acSubDir);
        unsigned __int64 uiPathLen = strlen(apcStr);
        char cLast = apcStr[uiPathLen - 1];
        if (cLast != '\\' && cLast != '/')
            strcat_s(apcStr, auiStrLen, "\\");
    }
    if (m_acFname[0])
        strcat_s(apcStr, auiStrLen, m_acFname);
    if (m_acExt[0])
    {
        if (m_acExt[0] != '.')
            strcat_s(apcStr, auiStrLen, ".");
        strcat_s(apcStr, auiStrLen, m_acExt);
    }
    return true;
}
