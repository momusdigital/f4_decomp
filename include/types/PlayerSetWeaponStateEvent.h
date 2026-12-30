// PlayerSetWeaponStateEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "WEAPON_STATE.h"
#include "shared/BSTValueEvent.h"

class PlayerSetWeaponStateEvent : public BSTValueEvent<enum WEAPON_STATE>
{
public:
};   // 0x8
