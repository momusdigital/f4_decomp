// CombatAcquireObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/BGSObjectInstance.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class CombatAcquireObject
{
public:
    bool IsValid() const;
    void Clear();
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    __declspec(align(4)) uint8_t hRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x0
    BGSObjectInstance Object;   // 0x8
    float fRadius;   // 0x18
    NiPoint3 Location;   // 0x1c
    float fAngle;   // 0x28
};   // 0x30
