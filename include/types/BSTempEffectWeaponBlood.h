// BSTempEffectWeaponBlood: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/BSTempEffect.h"

class NiAVObject;

class BSTempEffectWeaponBlood : public BSTempEffect
{
public:
    virtual ~BSTempEffectWeaponBlood();
    static BSTempEffectWeaponBlood *GetEffectForWeapon(NiAVObject *);
    static void ClearEffectForWeapon(NiAVObject *);
    static void ClearAllEffects();
    virtual int GetType() const;

    NiPointer<NiAVObject> spWeapon;   // 0x30
    float fBloodAmount;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetBlood(float, bool);
    void AddBlood(float);
};   // 0x40
