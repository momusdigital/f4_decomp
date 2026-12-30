// CombatUnreachableTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "types/BGSWorldLocation.h"

class BGSSaveFormBuffer;
class BGSWorldLocation;

class BGSLoadFormBuffer;
class CombatUnreachableTarget
{
public:
    float QDistance() const;
    void SetLocation(const BGSWorldLocation &, float);
    void SaveGame(BGSSaveFormBuffer *) const;

    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x0
    BGSWorldLocation TargetLocation;   // 0x8
    float fDistance;   // 0x20
    AITimeStamp fTimeStamp;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadGame(BGSLoadFormBuffer *);
};   // 0x28
