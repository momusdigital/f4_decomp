// hknpBSMaterial: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkClass;
class hknpBSMaterial : public hkReferencedObject
{
public:
    virtual ~hknpBSMaterial();

    unsigned int m_uiFilterInfo;   // 0x10
    unsigned int m_uiMaterialCRC;   // 0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x18
