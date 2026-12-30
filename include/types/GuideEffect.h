// GuideEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ActiveEffect.h"
#include "types/ClosestQuestTarget.h"

class ActiveEffect;
class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class EffectItem;
class MagicItem;
class TESObjectREFR;

class GuideEffect : public ActiveEffect
{
public:
    virtual ~GuideEffect();
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void Start();
    virtual void Finish();
    bool CreateGuide(TESObjectREFR *);

    ClosestQuestTarget closestTarget;   // 0x98
    __declspec(align(8)) uint8_t hazardsA[0x18];   // BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>, 0xb0
};   // 0xc8
