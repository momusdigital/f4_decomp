// CombatActor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatGroup;

class CombatActor
{
public:
    bool QFlag(int) const;
    void SetFlag(int, bool);
    void MergeData(const CombatActor &);
    void SaveGame(BGSSaveGameBuffer *, const CombatGroup *) const;
    void LoadGame(BGSLoadGameBuffer *, CombatGroup *);

    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x0
    float fWeightedDPS;   // 0x4
    float fCombatStrength;   // 0x8
    __declspec(align(4)) uint8_t Flags[0x4];   // CombatFlagsT<int>, 0xc
};   // 0x10
