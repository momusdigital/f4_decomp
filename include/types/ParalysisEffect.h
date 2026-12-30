// ParalysisEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ValueModifierEffect.h"

class ParalysisEffect : public ValueModifierEffect
{
public:
    virtual ~ParalysisEffect();
    virtual void Start();
    virtual void Update(float);
    virtual void Finish();
};   // 0xa8
