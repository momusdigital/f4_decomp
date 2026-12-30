// HeapBlockFreeHead: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/HeapBlock.h"

class HeapBlock;

class HeapBlockFreeHead : public HeapBlock
{
public:
    static void TreeInsert(HeapBlockFreeHead *&, HeapBlock *);
    static void TreeRemove(HeapBlock *);
    static HeapBlockFreeHead *TreeSearch(HeapBlockFreeHead *, unsigned __int64);

    unsigned __int64 uiParentPtrAndBlackBit;   // 0x20
    HeapBlockFreeHead *pLeftChild;   // 0x28
    HeapBlockFreeHead *pRightChild;   // 0x30
    HeapBlockFreeHead **ppRoot;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static HeapBlockFreeHead *GetPredecessor(HeapBlockFreeHead *);
    static HeapBlockFreeHead *GetSuccessor(HeapBlockFreeHead *);
};   // 0x40
