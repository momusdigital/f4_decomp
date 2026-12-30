// FrenzyEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/TargetValueModifierEffect.h"

class FrenzyEffect : public TargetValueModifierEffect
{
public:
    virtual ~FrenzyEffect();
    virtual float GetTargetValue() const;
    virtual void Start();
    virtual void Finish();
};   // 0xa8
