// hkLocalFrameGroup: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

class hkClass;
class hkLocalFrameGroup : public hkReferencedObject
{
public:
    virtual ~hkLocalFrameGroup();

    hkStringPtr m_name;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x18
