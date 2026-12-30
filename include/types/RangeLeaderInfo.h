// RangeLeaderInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"

class BGSSaveGameBuffer;

class BGSLoadGameBuffer;
class RangeLeaderInfo
{
public:
    void SaveGame(BGSSaveGameBuffer *) const;

    AITimeStamp fExpiration;   // 0x0
    __declspec(align(8)) uint8_t FollowersA[0x18];   // BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>, 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadGame(BGSLoadGameBuffer *);
};   // 0x20
