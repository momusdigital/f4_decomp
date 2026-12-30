// hknpRefWorldCinfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hknpWorldCinfo.h"

class hknpRefWorldCinfo : public hkReferencedObject
{
public:
    virtual ~hknpRefWorldCinfo();

    hknpWorldCinfo m_info;   // 0x10
};   // 0x110
