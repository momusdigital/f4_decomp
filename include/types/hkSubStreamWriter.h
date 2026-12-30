// hkSubStreamWriter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStreamWriter.h"

class hkBool;
struct hkResult;
class hkStreamWriter;

class hkSubStreamWriter : public hkStreamWriter
{
public:
    virtual ~hkSubStreamWriter();
    virtual hkBool isOk() const;
    virtual int write(const void *, int);
    virtual void flush();
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int, int);
    virtual int tell() const;

    hkStreamWriter *m_childStream;   // 0x10
    int m_startOffset;   // 0x18
};   // 0x20
