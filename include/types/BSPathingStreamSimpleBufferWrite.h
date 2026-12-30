// BSPathingStreamSimpleBufferWrite: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSPathingStreamWrite.h"

class BSFixedString;

class BSPathingStreamSimpleBufferWrite : public BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamSimpleBufferWrite();
    virtual bool DoWrite(const BSFixedString &);
    virtual bool DoWrite(float);
    virtual bool DoWrite(unsigned __int64);
    virtual bool DoWrite(__int64);
    virtual bool DoWrite(unsigned int);
    virtual bool DoWrite(int);
    virtual bool DoWrite(unsigned short);
    virtual bool DoWrite(short);
    virtual bool DoWrite(unsigned char);
    virtual bool DoWrite(char);
    virtual bool DoWrite(bool);

    char *pBuffer;   // 0x8
    char *pPointer;   // 0x10
    unsigned int uiBufferSize;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x20
