// hkBinaryPackfileWriter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkPackfileWriter.h"

class hkBinaryPackfileWriter : public hkPackfileWriter
{
public:
    virtual ~hkBinaryPackfileWriter();

    hkBool m_writeSerializeIgnore;   // 0x138
};   // 0x140
