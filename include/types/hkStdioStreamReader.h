// hkStdioStreamReader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkSeekableStreamReader.h"

class hkBool;
struct hkResult;

class hkStdioStreamReader : public hkSeekableStreamReader
{
public:
    virtual ~hkStdioStreamReader();
    static hkStdioStreamReader *open(const char *);
    virtual int read(void *, int);
    virtual hkBool isOk() const;
    virtual int peek(void *, int);
    virtual hkResult seek(int, int);
    virtual int tell() const;

    void *m_handle;   // 0x10
    hkBool m_isOk;   // 0x18
};   // 0x20
