#include "f4_common.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// src: PC_PDB_2019 0x141897090

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResultEnum m_enum;
    hkResult(hkResultEnum e) : m_enum(e) { }
};

class hkStreamWriter
{
public:
    enum SeekWhence { SEEK_SET = 0, SEEK_CUR = 1, SEEK_END = 2 };
    virtual ~hkStreamWriter();
    virtual hkResult seek(int offset, SeekWhence whence);
};

class hkWin32StreamWriter : public hkStreamWriter
{
public:
    char pad008[8];
    void* m_handle;

    virtual hkResult seek(int offset, SeekWhence whence);
};

hkResult hkWin32StreamWriter::seek(int offset, SeekWhence whence)
{
    DWORD r = SetFilePointer(m_handle, offset, 0, whence);
    return hkResult(r == INVALID_SET_FILE_POINTER ? HK_FAILURE : HK_SUCCESS);
}
