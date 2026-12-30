// LoadingIdleAnimData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

struct LoadingIdleAnimData
{
public:
    BSFixedString EventName;   // 0x0
    BSFixedString AnimationFilename;   // 0x8
    __declspec(align(8)) uint8_t IdleHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS, 0x10
    __declspec(align(8)) uint8_t spAnimGraph[0x8];   // BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>, 0x18
    __declspec(align(8)) uint8_t spManager[0x8];   // BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>, 0x20
};   // 0x28
