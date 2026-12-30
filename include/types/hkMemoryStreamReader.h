// hkMemoryStreamReader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkSeekableStreamReader.h"

class hkBool;
struct hkResult;

class hkMemoryStreamReader : public hkSeekableStreamReader
{
public:
    virtual ~hkMemoryStreamReader();
    virtual int read(void *, int);
    virtual int skip(int);
    virtual hkBool isOk() const;
    virtual int peek(void *, int);
    virtual hkResult seek(int, int);

    char *m_buf;   // 0x10
    int m_bufCurrent;   // 0x18
    int m_bufSize;   // 0x1c
    int m_memType;   // 0x20
    hkBool m_hitEof;   // 0x24
};   // 0x28
