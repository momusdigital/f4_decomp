// FileFinder: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class NiFile;

struct _FILETIME;
class FileFinder
{
public:
    static bool AccessFile(const char *, int);
    static NiFile *GetFile(const char *, int, unsigned int, unsigned int);
    static NiFile *GetFile(const char *, int, unsigned int);
    static bool BuildFileArray(const char *, BSTArray<BSFixedString,BSTArrayHeapAllocator> &);
    static BSSimpleList<char const *> *BuildSingleFileList(const char *, const char *, unsigned int, BSSimpleList<char const *> *);
    static BSSimpleList<char const *> *BuildSingleFileList(const char *, const char *, BSSimpleList<char const *> *);
    static void DeleteFileNameList(BSSimpleList<char const *> *&);
    int Exist(const char *, char *, unsigned int, unsigned int);
    void _AddPath(const char *);
    static void CombineFileNames(char *, char *, char *);
    int LookForFile(char *, unsigned int, unsigned int);
    int LookForFile(char *, unsigned int);
    bool SearchCWD(int, int);
    bool SearchAlternateSubdirectories(int, int);
    static unsigned int PlatformBuildFileList(const char *, const char *, BSSimpleList<char const *> *);
    static bool PlatformFindSingleFile(const char *);

    BSTArray<char const *,BSTArrayHeapAllocator> PathA;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int Locate(const char *, char *, unsigned int, unsigned int);
    static void Close();
    static BSSimpleList<char const *> *BuildFileList(const char *, const char *, unsigned int, BSSimpleList<char const *> *);
    static BSSimpleList<char const *> *BuildFileList(const char *, const char *);
    static bool GetFileTime(const char *, _FILETIME &, unsigned int);
    static bool GetFileTime(const char *, _FILETIME &);
    static bool PlatformGetFileTime(const char *, _FILETIME &);
};   // 0x18
