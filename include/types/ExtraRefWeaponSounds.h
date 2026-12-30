// ExtraRefWeaponSounds: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSoundHandle.h"

class BGSSoundKeywordMapping;

class ExtraRefWeaponSounds : public BSExtraData
{
public:
    virtual ~ExtraRefWeaponSounds();

    const BGSSoundKeywordMapping *pMapping;   // 0x18
    BSSoundHandle AttackHandle;   // 0x20
    BSSoundHandle ReverbHandle;   // 0x28
};   // 0x30
