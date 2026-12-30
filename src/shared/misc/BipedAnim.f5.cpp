// Functions of shared/misc/BipedAnim in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429af720  shared/misc/BipedAnim.cpp:114
// src: PC_PDB_2019 0x1429af720: fBodyMorphWeaponAdjustMult. One definition, two functions: its dynamic initializer 0x1429af720 and its atexit
// destructor 0x142b59ae0.
SettingT<GameSettingCollection> fBodyMorphWeaponAdjustMult("fBodyMorphWeaponAdjustMult", 0.5f);
