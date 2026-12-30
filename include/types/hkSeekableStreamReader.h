// hkSeekableStreamReader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStreamReader.h"

struct hkResult;

class hkSeekableStreamReader : public hkStreamReader
{
public:
    virtual ~hkSeekableStreamReader();
    virtual hkResult seek(int, int);
    virtual int tell() const;
    virtual hkSeekableStreamReader *isSeekTellSupported();
};   // 0x10
