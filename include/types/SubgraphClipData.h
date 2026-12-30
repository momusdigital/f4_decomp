// SubgraphClipData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

struct SubgraphClipData
{
public:
    BSFixedString RootBehaviorName;   // 0x0
    __declspec(align(8)) uint8_t mAnimationToAnimationFilepath[0x30];   // BSTHashMap<BSFixedString,BSFixedString,BSTDefaultScatterTable>, 0x8
    __declspec(align(8)) uint8_t spBoundAnimHolderA[0x18];   // BSTArray<BSTSmartPointer<BoundAnimationData,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeap, 0x38
    bool bPermanent;   // 0x50
    bool bBindingsAddedToSingleton;   // 0x51
};   // 0x58
