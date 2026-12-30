// hkaBoneAttachment: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkMatrix4f.h"
#include "types/hkStringPtr.h"

class hkaBoneAttachment : public hkReferencedObject
{
public:
    virtual ~hkaBoneAttachment();

    hkStringPtr m_originalSkeletonName;   // 0x10
    hkMatrix4f m_boneFromAttachment;   // 0x20
    __declspec(align(8)) uint8_t m_attachment[0x8];   // hkRefVariant, 0x60
    hkStringPtr m_name;   // 0x68
    short m_boneIndex;   // 0x70
};   // 0x80
