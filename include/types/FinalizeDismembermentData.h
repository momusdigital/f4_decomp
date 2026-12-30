// FinalizeDismembermentData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct FinalizeDismembermentData
{
public:
    __declspec(align(8)) uint8_t DetachObjects[0x38];   // BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>, 0x0
    __declspec(align(8)) uint8_t UncullObjects[0x38];   // BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>, 0x38
    __declspec(align(8)) uint8_t CachedHavokPhysicsSaveLoadData[0x38];   // BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>, 0x70
};   // 0xa8
