// ArchiveManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"

class Archive;
class ArchiveFile;
class BSFileEntry;
class BSHash;

class ArchiveManager
{
public:
    static bool OpenMasterArchives();
    static Archive *OpenArchive(const char *, unsigned short, bool);
    static Archive *GetArchive(const char *);
    static bool RemoveArchive(Archive *);
    static void CloseAll();
    static ArchiveFile *GetFile(const char *, unsigned int, int);
    static Archive *GetArchiveForFile(const char *, int);
    static bool FindFile(const char *, int);
    static ArchiveFile *GetFileByFileEntry(int, BSFileEntry *, unsigned int, const char *);
    static bool GetFileNameForFileEntry(int, BSFileEntry *, char *);
    static Archive *GetArchiveForFileEntry(BSFileEntry *);
    static void AddToFileList(BSSimpleList<char const *> *, const char *, const char *, int);
    static BSHash **AddArchiveToFileList(Archive *, unsigned int, BSHash **, BSHash &, BSHash &, BSSimpleList<char const *> *, const char *);
    static bool GetRandomFileNameForDirectory(const char *, char *, int);
    static bool GetFileNameForSmallestFileInDirectory(const char *, char *, int);
    static void InvalidateFileInArchives(BSHash &, BSHash &, unsigned int);
    static void LoadInvalidationFile(const char *);
    static bool InvalidateFile(const char *);
    static int GetArchiveTypeFromFileExtension(const char *);
    static const char *TrimFileName(const char *);
    static void CleanupArchiveStringsAfterStartup();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void Init(bool, const char *, const char *, unsigned __int64);
    static void SetInvalidation(bool, const char *);
    static void Shutdown();
    static bool CloseArchive(Archive *);
    static bool CloseArchive(const char *);
    static BSFileEntry *GetFileEntryForFile(int, BSHash &, BSHash &, const char *);
    static bool WildCardMatch(const char *, BSHash *);
    static bool OutputProfileStats(char *);
    static void SetStartupFinished();
    static int QRetainDirectoryStringTable();
    static int QRetainFilenameStringTable();
    static int QRetainFilenameOffsetTable();
    static char *QMasterFilePath();
};   // 0x1
