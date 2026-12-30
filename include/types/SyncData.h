// SyncData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSFixedString;

class SyncData
{
public:
    bool ContainsEvent(const BSFixedString &) const;

    __declspec(align(8)) uint8_t EventToSceneDataM[0x38];   // BSTObjectArena<BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData>,BST, 0x0
    __declspec(align(8)) uint8_t EventToSceneDataLookup[0x30];   // BSTHashMap<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData &,BSTDefaultScatt, 0x38
    unsigned int EventToSceneCRC;   // 0x68
};   // 0x70
