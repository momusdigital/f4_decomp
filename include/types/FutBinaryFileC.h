// FutBinaryFileC: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct _iobuf;

class FutBinaryFileC
{
public:
    virtual ~FutBinaryFileC();
    virtual void openForRead();
    virtual void openForOverwrite();
    virtual void openForUpdate();
    virtual void openForAppend();
    virtual bool writeHeader(const void *, unsigned int, unsigned int);
    virtual bool readHeader(void *, unsigned int, unsigned int);
    virtual bool write(const void *, unsigned int, unsigned int);
    virtual bool read(void *, unsigned int, unsigned int);
    virtual bool seek(long);
    virtual void close();
    virtual bool valid() const;

    __declspec(align(8)) uint8_t m_fname[0x20];   // std::basic_string<char,std::char_traits<char>,std::allocator<char> >, 0x8
    __declspec(align(8)) uint8_t fileId[0x20];   // std::basic_string<char,std::char_traits<char>,std::allocator<char> >, 0x28
    _iobuf *fptr;   // 0x48
};   // 0x50
