// CombatPositionMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class NiPoint3;

class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap,BSTSingletonSDMOpStaticBuffer>
{
public:
    bool CheckPosition(Actor *, const NiPoint3 &) const;
    bool CheckLOF(Actor *, const NiPoint3 &) const;
    bool CheckAllyLOF(Actor *, const NiPoint3 &) const;
    bool HasReservedPosition(Actor *, int) const;
    bool GetReservedPosition(Actor *, NiPoint3 &, int) const;
    void ReservePosition(Actor *, const NiPoint3 &, int);
    void UnreservePosition(Actor *, int);
    void CalculateUnreservedArc(Actor *, const NiPoint3 &, float, float &, float &) const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
    bool CalculateLOFLocation(Actor *, NiPoint3 &) const;

    __declspec(align(8)) uint8_t Map[0x30];   // BSTHashMap<CombatPositionMap::Key,CombatPosition,BSTDefaultScatterTable>, 0x8
    BSReadWriteLock Lock;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float CalculateLOFRadius(Actor *) const;
    float CalculatePositionRadius(float) const;
    float CalculatePositionRadius(Actor *) const;
    bool CheckReservedActorValid(Actor *, Actor *) const;
};   // 0x40
