// NiPath: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiPath
{
public:
    static unsigned __int64 ConvertToAbsolute(char *, unsigned __int64, const char *, const char *);
    static unsigned __int64 ConvertToAbsolute(char *, unsigned __int64);
    static unsigned __int64 ConvertToAbsolute(char *, unsigned __int64, const char *);
    static void RemoveSlashDotSlash(char *);
    static void RemoveDotDots(char *);
    static bool GetExecutableDirectory(char *, unsigned __int64);
    static bool Standardize(char *);
    static char *StripAbsoluteBase(char *);
    static const char *StripAbsoluteBase(const char *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool IsUniqueAbsolute(const char *);
    static unsigned __int64 ConvertToRelative(char *, unsigned __int64, const char *, const char *);
    static bool GetCurrentWorkingDirectory(char *, unsigned __int64);
    static void ReplaceInvalidFilenameCharacters(char *, char);
};   // 0x1
