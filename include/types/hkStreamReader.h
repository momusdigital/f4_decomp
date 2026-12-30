// hkStreamReader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkBool;
class hkSeekableStreamReader;

class hkStreamReader : public hkReferencedObject
{
public:
    virtual ~hkStreamReader();
    virtual hkBool isOk() const;
    virtual int read(void *, int);
    virtual int skip(int);
    virtual int peek(void *, int);
    virtual hkSeekableStreamReader *isSeekTellSupported();
};   // 0x10
