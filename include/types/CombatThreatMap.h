// CombatThreatMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/TESObjectWEAP.h"

class Actor;
class BGSAttackData;
class BGSExplosion;
class BGSLoadGameBuffer;
class CombatPathingRequest;
class CombatThreat;
class CombatThreatData;
class NiPoint3;
class Projectile;
class TESForm;
class TESObjectREFR;

class BGSSaveGameBuffer;
class CombatThreatMap : public BSTSingletonSDM<CombatThreatMap,BSTSingletonSDMOpStaticBuffer>
{
public:
    void UpdateThreats();
    void RemoveThreat(TESForm *);
    void RemoveAllThreats();
    void AddThreat(const CombatThreatData &);
    void AddThreat(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &, const NiPointer<BGSAttackData> &);
    void AddThreat(TESObjectREFR *, float, float, float);
    void AddThreat(TESObjectREFR *, BGSExplosion *, float);
    void AddThreat(Projectile *);
    CombatThreat *GetThreat(unsigned int);
    float CalculateThreatScore(Actor *, const NiPoint3 &, float, float, const CombatThreat *) const;
    void SetupPathingRequest(CombatPathingRequest *) const;
    void LoadGame(BGSLoadGameBuffer *);
    float CalculateExplosionThreatRadius(BGSExplosion *) const;

    __declspec(align(8)) uint8_t ThreatMap[0x30];   // BSTHashMap<unsigned int,NiPointer<CombatThreat>,BSTDefaultScatterTable>, 0x8
    BSReadWriteLock Lock;   // 0x38
    AITimeStamp fLastThreatAddedTimeStamp;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveGameBuffer *) const;
};   // 0x48
