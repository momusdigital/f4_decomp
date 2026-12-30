// hkTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkStringBuf;

class hkTask : public hkReferencedObject
{
public:
    virtual ~hkTask();
    virtual void process();
    virtual void *getSpuElf();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
};   // 0x10
