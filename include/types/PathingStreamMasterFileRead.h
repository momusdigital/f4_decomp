// PathingStreamMasterFileRead: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSPathingStreamRead.h"

class BSFixedString;
class TESFile;

class PathingStreamMasterFileRead : public BSPathingStreamRead
{
public:
    virtual ~PathingStreamMasterFileRead();
    virtual bool DoRead(BSFixedString &);
    virtual bool DoRead(float &);
    virtual bool DoRead(unsigned __int64 &);
    virtual bool DoRead(__int64 &);
    virtual bool DoRead(unsigned int &);
    virtual bool DoRead(int &);
    virtual bool DoRead(unsigned short &);
    virtual bool DoRead(short &);
    virtual bool DoRead(unsigned char &);
    virtual bool DoRead(char &);
    virtual bool DoRead(bool &);
    virtual bool DoReadNumericID(unsigned int &, bool &);
    virtual bool DoReadNumericID(unsigned int &);

    char *pPointer;   // 0x8
    TESFile *pFile;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x18
