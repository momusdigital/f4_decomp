// hkStringObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

class hkStringObject : public hkReferencedObject
{
public:
    virtual ~hkStringObject();

    hkStringPtr m_string;   // 0x10
};   // 0x18
