// hkbnpRagdollSkeletonRemapData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbnpRagdollSkeletonRemapData : public hkReferencedObject
{
public:
    virtual ~hkbnpRagdollSkeletonRemapData();

    __declspec(align(8)) uint8_t RagdollSkeletonRemapper[0x30];   // BSTHashMap<short,short,BSTDefaultScatterTable>, 0x10
};   // 0x40
