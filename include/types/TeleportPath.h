// TeleportPath: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"

struct ParentSpaceNode;
struct TeleportLink;

class TeleportPath
{
public:
    void Clear();
    float ComputeLength();

    BSTArray<ParentSpaceNode,BSTArrayHeapAllocator> Spaces;   // 0x0
    BSTArray<TeleportLink,BSTArrayHeapAllocator> Doors;   // 0x18
    NiPoint3 Start;   // 0x30
    NiPoint3 End;   // 0x3c
    bool bWorldMapOnly;   // 0x48
};   // 0x50
