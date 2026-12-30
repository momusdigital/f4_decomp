// ExtraFollower: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class Actor;

class ExtraFollower : public BSExtraData
{
public:
    virtual ~ExtraFollower();
    void RemoveNonFollowers(Actor &);

    __declspec(align(8)) uint8_t ActorFollowerArray[0x18];   // BSTArray<ExtraFollower::FollowerInfo,BSTArrayHeapAllocator>, 0x18
};   // 0x30
