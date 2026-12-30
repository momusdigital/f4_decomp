// SummonCreatureEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/ActiveEffect.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
class NiPoint3;
class SummonPlacementEffect;

class ActiveEffect;
class EffectItem;
class MagicItem;
class SummonCreatureEffect : public ActiveEffect
{
public:
    virtual ~SummonCreatureEffect();
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();
    virtual void Update(float);
    void DoSummon();
    bool GetBestSummonLocation(Actor *, NiPoint3 &);
    virtual void SetLocation(const NiPoint3 &);
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void FinishLoadGame(BGSLoadFormBuffer *);
    virtual void HandleEvent(const BSFixedString &);

    NiPoint3 AppearLocation;   // 0x98
    NiPoint3 AppearRotation;   // 0xa4
    __declspec(align(4)) uint8_t hSummonedCreature[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0xb0
    NiPointer<SummonPlacementEffect> spSummonVisual;   // 0xb8
    bool bPlacement;   // 0xc0
    bool bSummonStarted;   // 0xc1
    bool bSummonVisualPlaced;   // 0xc2

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
    static float computeDesirability(Actor *, const NiPoint3 &);
};   // 0xc8
