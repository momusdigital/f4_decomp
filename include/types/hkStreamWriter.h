// hkStreamWriter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkBool;
struct hkResult;

class hkStreamWriter : public hkReferencedObject
{
public:
    virtual ~hkStreamWriter();
    virtual hkBool isOk() const;
    virtual int write(const void *, int);
    virtual void flush();
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int, int);
    virtual int tell() const;
    virtual hkBool isBuffered() const;
};   // 0x10
