// LightEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/ActiveEffect.h"

class BGSLoadFormBuffer;
class NiLight;

class ActiveEffect;
class Actor;
class EffectItem;
class MagicItem;
class LightEffect : public ActiveEffect
{
public:
    virtual ~LightEffect();
    void AttachLight();
    virtual void FinishLoadGame(BGSLoadFormBuffer *);

    NiPointer<NiLight> spPointLight;   // 0x98

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
    void DetachLight();
};   // 0xa0
