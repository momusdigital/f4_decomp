// BGSRangeFormationsSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton,BSTSingletonSDMOpStaticBuffer>
{
public:
    void Update();
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    BSReadWriteLock MapsLock;   // 0x4
    __declspec(align(8)) uint8_t FollowerInfoMap[0x30];   // BSTHashMap<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTDef, 0x10
    __declspec(align(8)) uint8_t LeaderInfoMap[0x30];   // BSTHashMap<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTDefau, 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Revert(BGSLoadGameBuffer *);
};   // 0x70
