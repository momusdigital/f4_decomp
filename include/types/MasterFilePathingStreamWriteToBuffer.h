// MasterFilePathingStreamWriteToBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSPathingStreamWrite.h"

class BSFixedString;

class MasterFilePathingStreamWriteToBuffer : public BSPathingStreamWrite
{
public:
    virtual ~MasterFilePathingStreamWriteToBuffer();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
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
    virtual bool DoWriteNumericID(unsigned int);

    char *pPointer;   // 0x8
};   // 0x10
