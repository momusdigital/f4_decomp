// Functions of game/interface/hud/HUDMarkerData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a7a7c0  game/interface/hud/HUDMarkerData.cpp:28
// src: PC_PDB_2019 0x142a7a7c0: fCompMarkerHeight. One definition, two functions: its dynamic initializer 0x142a7a7c0 and its atexit
// destructor 0x142bc94c0.
SettingT<INISettingCollection> fCompMarkerHeight("fCompMarkerHeight:Interface", 18.0f);
