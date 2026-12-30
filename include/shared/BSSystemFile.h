#pragma once
#include "f4_common.h"

class BSSystemFileAsyncFunctor;
struct _FILETIME;
class BSSystemFile {
public:
    // src: PC_PDB_2019
    enum SeekMode
    {
        SM_SET,
        SM_CUR,
        SM_END,
    };

    // src: PC_PDB_2019
    enum AccessMode
    {
        AM_RDONLY,
        AM_RDWR,
        AM_WRONLY,
    };

    // src: PC_PDB_2019
    enum OpenMode
    {
        OM_NONE,
        OM_APPEND,
        OM_CREAT,
        OM_TRUNC,
        OM_EXCL,
    };

    // src: PC_PDB_2019
    enum ErrorCode
    {
        EC_NONE,
        EC_INVALID_FILE,
        EC_NOT_EXIST,
        EC_ALREADY_EXISTS,
        EC_INVALID_PATH,
        EC_NO_PERMISSION,
        EC_FAILED,
    };

    unsigned int uiFlags;
    void* hFile;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int GetErrorCode(unsigned int);
    int Read(void *, unsigned __int64, unsigned __int64 &) const;
    int ReadAt(void *, unsigned __int64, unsigned __int64, unsigned __int64 &) const;
    int Write(const void *, unsigned __int64, unsigned __int64 &) const;
    int Seek(__int64, int, unsigned __int64 &) const;
    int GetSize(unsigned __int64 &) const;
    int Flush() const;
    int ReadAsync(void *, unsigned __int64, unsigned __int64, BSSystemFileAsyncFunctor &) const;
    int WriteAsync(const void *, unsigned __int64, unsigned __int64, BSSystemFileAsyncFunctor &) const;
    static int DeleteFileA(const char *);
    static int RenameFile(const char *, const char *, bool);
    static int SetTime(const char *, const _FILETIME *, const _FILETIME *, const _FILETIME *);
    int DoOpen(const char *, int, int, unsigned __int64);
    int DoRead(void *, unsigned __int64, unsigned __int64 &) const;
    int DoReadAt(void *, unsigned __int64, unsigned __int64, unsigned __int64 &) const;
    int DoWrite(const void *, unsigned __int64, unsigned __int64 &) const;
    int DoWriteAt(const void *, unsigned __int64, unsigned __int64, unsigned __int64 &) const;
    int DoSeek(__int64, int, unsigned __int64 &) const;
    int DoSetEndOfFile() const;
    int DoGetSize(unsigned __int64 &) const;
    int DoFlush() const;
    int DoReadAsync(void *, unsigned __int64, unsigned __int64, BSSystemFileAsyncFunctor &) const;
    int DoWriteAsync(const void *, unsigned __int64, unsigned __int64, BSSystemFileAsyncFunctor &) const;
    int DoTruncate(unsigned __int64) const;
    void DoClose();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int SetEndOfFile() const;
    int Truncate(unsigned __int64) const;
    static int GetSizeOfFile(const char *, unsigned __int64 &);
    static int CopyFileA(const char *, const char *, bool);
    static void SetErrorCallback(void *);
    void Invalidate();
};
