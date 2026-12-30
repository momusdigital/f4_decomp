// hkBufferedStreamReader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkSeekableStreamReader.h"

class hkBool;
class hkSeekableStreamReader;
class hkStreamReader;

class hkBufferedStreamReader : public hkSeekableStreamReader
{
public:
    virtual ~hkBufferedStreamReader();
    virtual int read(void *, int);
    virtual int skip(int);
    virtual int peek(void *, int);
    virtual hkBool isOk() const;
    virtual int tell() const;

    hkStreamReader *m_stream;   // 0x10
    hkSeekableStreamReader *m_seekStream;   // 0x18
    __declspec(align(8)) uint8_t m_buf[0x18];   // hkBufferedStreamReader::Buffer, 0x20
};   // 0x38
