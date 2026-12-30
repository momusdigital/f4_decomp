// BaseTreeData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiMatrix3.h"

struct BoneData;

struct BaseTreeData : public BSIntrusiveRefCounted
{
public:
    BSTArray<BoneData,BSTArrayHeapAllocator> kBranchBoneData;   // 0x8
    BSTArray<NiMatrix3,BSTArrayHeapAllocator> kParentWorldBoneRotations;   // 0x20
};   // 0x38
