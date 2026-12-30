// PersistentPassList: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSRenderPass;
class NiCamera;

struct PersistentPassList
{
public:
    void Clear();
    void AlphaSort(const NiCamera *, bool);

    BSRenderPass *pHead;   // 0x0
    BSRenderPass *pTail;   // 0x8
};   // 0x10
