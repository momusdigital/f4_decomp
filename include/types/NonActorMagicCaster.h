// NonActorMagicCaster: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ExtraMagicCaster.h"

class Actor;
class MagicItem;
class TESObjectREFR;

class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    virtual ~NonActorMagicCaster();
    virtual void CastSpellImmediate(MagicItem *, bool, TESObjectREFR *, float, bool, float, Actor *);

    TESObjectREFR *pCasterObject;   // 0x60
    __declspec(align(4)) uint8_t hBlameActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x68
};   // 0x70
