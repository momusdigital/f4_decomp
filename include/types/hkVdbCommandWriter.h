// hkVdbCommandWriter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStreamWriter.h"

class hkBool;
class hkStreamWriter;

class hkVdbCommandWriter : public hkStreamWriter
{
public:
    virtual ~hkVdbCommandWriter();
    virtual void flush();
    virtual hkBool isOk() const;
    virtual int write(const void *, int);
    void writeCommand(hkBool);

    __declspec(align(8)) uint8_t m_buffer[0x10];   // hkArray<char,hkContainerDebugAllocator>, 0x10
    hkStreamWriter *m_writer;   // 0x20
    int m_writePos;   // 0x28
    unsigned char m_command;   // 0x2c
};   // 0x30
