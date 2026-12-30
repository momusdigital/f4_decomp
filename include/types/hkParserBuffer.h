// hkParserBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkBool;
class hkStreamReader;
struct hkSubString;

class hkParserBuffer : public hkReferencedObject
{
public:
    virtual ~hkParserBuffer();
    hkBool match(const char *, int);
    hkBool match(const char *);
    hkBool matchAndConsume(const char *);
    char getChar();
    hkSubString getLexeme(int, int) const;
    char nextChar();
    void advance(int);
    void rewindChar();
    int getPostSize() const;
    int requirePostSize(int);
    int read(int);
    void lexemeCommit();
    void bufferCommit();

    int m_bufferStart;   // 0x10
    int m_lexemeStart;   // 0x14
    char *m_pos;   // 0x18
    __declspec(align(8)) uint8_t m_buffer[0x10];   // hkArray<char,hkContainerHeapAllocator>, 0x20
    hkStreamReader *m_reader;   // 0x30
    int m_row;   // 0x38
    int m_col;   // 0x3c
};   // 0x40
