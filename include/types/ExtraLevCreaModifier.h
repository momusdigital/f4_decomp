// ExtraLevCreaModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class ExtraLevCreaModifier : public BSExtraData
{
public:
    virtual ~ExtraLevCreaModifier();
    float GetMultiplier() const;
    static float GetMultiplier(int);

    int eModifier;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int GetAllBelowForce() const;
};   // 0x20
