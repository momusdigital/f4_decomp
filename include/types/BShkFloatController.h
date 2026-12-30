// BShkFloatController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BShkNonTransformController.h"

class hkbGeneratorOutput;

class BShkFloatController : public BShkNonTransformController
{
public:
    virtual ~BShkFloatController();
    float GetRawValue(const hkbGeneratorOutput &) const;
};   // 0x18
