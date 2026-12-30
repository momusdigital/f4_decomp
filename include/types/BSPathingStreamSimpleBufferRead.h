// BSPathingStreamSimpleBufferRead: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSPathingStreamRead.h"

class BSFixedString;

class BSPathingStreamSimpleBufferRead : public BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamSimpleBufferRead();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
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
    virtual unsigned int GetStaticDataVersionNumber() const;
    virtual unsigned int GetDynamicDataVersionNumber() const;

    const char *pBuffer;   // 0x8
    const char *pPointer;   // 0x10
    unsigned int uiBufferSize;   // 0x18
};   // 0x20
