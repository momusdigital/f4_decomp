// BGSImpactManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"

class Actor;
struct BGSCollisionSoundEvent;
struct BGSCombatImpactEvent;
struct BGSFootstepEvent;
class BGSImpactData;
class BGSImpactDataSet;
class BSFixedString;
class NiPoint3;
class NiPoint3A;
class TESObjectREFR;

class BGSImpactManager : public BSTEventSink<BGSFootstepEvent>, public BSTEventSink<BGSCombatImpactEvent>, public BSTEventSink<BGSCollisionSoundEvent>, public BSTSingletonSDM<BGSImpactManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BGSImpactManager();
    virtual int ProcessEvent(const BGSCollisionSoundEvent &, BSTEventSource<BGSCollisionSoundEvent> *);
    virtual int ProcessEvent(const BGSCombatImpactEvent &, BSTEventSource<BGSCombatImpactEvent> *);
    virtual int ProcessEvent(const BGSFootstepEvent &, BSTEventSource<BGSFootstepEvent> *);
    void CleanCollisionSoundHistory(unsigned __int64);
    bool PlayImpactEffect(TESObjectREFR *, BGSImpactDataSet *, const BSFixedString &, const NiPoint3A &, float, bool, bool);
    bool PlayImpactEffect(TESObjectREFR *, const char *, const char *, const NiPoint3A &, float, bool, bool);
    void KnockAreaEffect(TESObjectREFR *, float, float);
    void ApplyActorKnockEffect(Actor *, const NiPoint3 &, float, float);
    void DoFootstepFX(const BGSImpactData &, Actor &, const char *);

    __declspec(align(8)) uint8_t CollisionSoundHistory[0x8];   // BSTList<BGSImpactManager::CollisionSoundHistoryItem,BSTListHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t DebugManager[0x30];   // BGSImpactManager::ImpactDebugDataManager, 0x28
};   // 0x58
