// InvisibilityEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ValueModifierEffect.h"

class BGSLoadFormBuffer;

class InvisibilityEffect : public ValueModifierEffect
{
public:
    virtual ~InvisibilityEffect();
    virtual void FinishLoadGame(BGSLoadFormBuffer *);
    virtual void Start();
    virtual void Finish();
};   // 0xa8
