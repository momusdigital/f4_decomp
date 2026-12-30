// hkOffsetOnlyStreamWriter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStreamWriter.h"

class hkBool;
struct hkResult;

class hkOffsetOnlyStreamWriter : public hkStreamWriter
{
public:
    virtual ~hkOffsetOnlyStreamWriter();
    virtual hkBool isOk() const;
    virtual int write(const void *, int);
    virtual hkResult seek(int, int);

    int m_offset;   // 0x10
    int m_eofOffset;   // 0x14
};   // 0x18
