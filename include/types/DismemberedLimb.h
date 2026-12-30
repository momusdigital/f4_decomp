// DismemberedLimb: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/BGSObjectInstance.h"

class DismemberedLimb
{
public:
    BSTArray<BGSObjectInstance,BSTArrayHeapAllocator> ObjectArray;   // 0x0
    BSFixedString DismemberRoot;   // 0x18
    float fOffset;   // 0x20
    unsigned char cLimb;   // 0x24
    bool bLimbExploded;   // 0x25
    bool bObjectArrayIdentical;   // 0x26
    bool bLimbRemoved;   // 0x27
    bool bDisintegrationEffect;   // 0x28
};   // 0x30
