// hkBufferedStreamWriter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkStreamWriter.h"

class hkBool;
class hkClass;
struct hkResult;
class hkStreamWriter;

class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    virtual ~hkBufferedStreamWriter();
    virtual int write(const void *, int);
    virtual void flush();
    virtual hkBool isOk() const;
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int, int);
    virtual int tell() const;
    virtual hkBool isBuffered() const;
    virtual const hkClass *getClassType() const;
    int flushBuffer();

    hkStreamWriter *m_stream;   // 0x10
    char *m_buf;   // 0x18
    int m_bufSize;   // 0x20
    int m_bufCapacity;   // 0x24
    hkBool m_ownBuffer;   // 0x28
};   // 0x30
