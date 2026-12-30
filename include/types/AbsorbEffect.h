// AbsorbEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ValueModifierEffect.h"

class AbsorbEffect : public ValueModifierEffect
{
public:
    virtual ~AbsorbEffect();
    virtual void ModifyOnStart();
    virtual void ModifyOnUpdate(float);
};   // 0xa8
