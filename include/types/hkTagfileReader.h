// hkTagfileReader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkDataObject;
class hkDataWorld;
class hkStreamReader;

class hkTagfileReader : public hkReferencedObject
{
public:
    virtual ~hkTagfileReader();
    virtual hkDataObject load(hkStreamReader *, hkDataWorld &);
};   // 0x10
