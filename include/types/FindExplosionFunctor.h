// FindExplosionFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

class BGSExplosion;
class Explosion;

class FindExplosionFunctor
{
public:
    BGSExplosion *pExplosionBase;   // 0x0
    NiPointer<TESObjectREFR> spOwner;   // 0x8
    NiPointer<Explosion> spFoundExplosion;   // 0x10
};   // 0x18
