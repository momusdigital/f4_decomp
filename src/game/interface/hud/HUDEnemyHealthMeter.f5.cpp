// Functions of game/interface/hud/HUDEnemyHealthMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a79b90  game/interface/hud/HUDEnemyHealthMeter.cpp:23
// src: PC_PDB_2019 0x142a79b90: fSpacingBetweenStarAndSkull. One definition, two functions: its dynamic initializer 0x142a79b90 and its atexit
// destructor 0x142bc88f0.
SettingT<INISettingCollection> fSpacingBetweenStarAndSkull("fSpacingBetweenStarAndSkull:Interface", 4.0f);
