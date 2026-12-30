// hknpShapeMassProperties: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkCompressedMassProperties.h"

class hkClass;
struct hknpShapeMassProperties : public hkReferencedObject
{
public:
    virtual ~hknpShapeMassProperties();

    hkCompressedMassProperties m_compressedMassProperties;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x30
