// hkBinaryTagfileReader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkTagfileReader.h"

class hkDataObject;
class hkDataWorld;
class hkStreamReader;

class hkBinaryTagfileReader : public hkTagfileReader
{
public:
    virtual ~hkBinaryTagfileReader();
    virtual hkDataObject load(hkStreamReader *, hkDataWorld &);
};   // 0x10
