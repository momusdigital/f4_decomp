// hkTagfileWriter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkTagfileWriter : public hkReferencedObject
{
public:
    virtual ~hkTagfileWriter();
    virtual void save();
};   // 0x10
