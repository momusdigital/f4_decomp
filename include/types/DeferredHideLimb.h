// DeferredHideLimb: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"

class NiNode;

struct DeferredHideLimb
{
public:
    float fDismemberTimer;   // 0x0
    int eLimbIndex;   // 0x4
    NiPointer<NiNode> spDismemberedLimbRoot;   // 0x8
    NiPointer<NiNode> spReplacementLimb;   // 0x10
    DeferredHideLimb *pNext;   // 0x18
    bool bExplosion;   // 0x20
};   // 0x28
