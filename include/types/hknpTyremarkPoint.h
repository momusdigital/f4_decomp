// hknpTyremarkPoint: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkClass;
struct hknpTyremarkPoint
{
public:
    hkVector4f m_pointLeft;   // 0x0
    hkVector4f m_pointRight;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    float getTyremarkStrength() const;
};   // 0x20
