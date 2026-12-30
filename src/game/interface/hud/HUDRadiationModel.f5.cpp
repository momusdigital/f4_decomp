// Functions of game/interface/hud/HUDRadiationModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a81180  game/interface/hud/HUDRadiationModel.cpp:39
// src: PC_PDB_2019 0x142a81180: fPowerArmorEnvironmentalRadsMultiplier. One definition, two functions: its dynamic initializer 0x142a81180 and its atexit
// destructor 0x142bcae40.
SettingT<INISettingCollection> fPowerArmorEnvironmentalRadsMultiplier("fPowerArmorEnvironmentalRadsMultiplier:Interface", 5.0f);
