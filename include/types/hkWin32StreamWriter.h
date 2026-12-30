// hkWin32StreamWriter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStreamWriter.h"

class hkBool;
struct hkResult;

class hkWin32StreamWriter : public hkStreamWriter
{
public:
    virtual ~hkWin32StreamWriter();
    static hkWin32StreamWriter *open(const char *, int);
    void close();
    virtual hkBool isOk() const;
    virtual hkResult seek(int, int);
    virtual int tell() const;

    void *m_handle;   // 0x10
};   // 0x18
