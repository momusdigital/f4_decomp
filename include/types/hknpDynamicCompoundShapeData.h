// hknpDynamicCompoundShapeData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hknpDynamicCompoundShapeData : public hkReferencedObject
{
public:
    virtual ~hknpDynamicCompoundShapeData();

    __declspec(align(8)) uint8_t m_aabbTree[0x28];   // hknpDynamicCompoundShapeTree, 0x10
};   // 0x38
