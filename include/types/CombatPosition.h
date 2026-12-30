// CombatPosition: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BGSSaveGameBuffer;
class NiPoint3;

class BGSLoadGameBuffer;
class CombatPosition
{
public:
    const NiPoint3 &QLocation() const;
    float QRadius() const;
    bool CheckOverlap(const CombatPosition &) const;
    void SaveGame(BGSSaveGameBuffer *) const;

    NiPoint3 Location;   // 0x0
    float fRadius;   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadGame(BGSLoadGameBuffer *);
};   // 0x10
