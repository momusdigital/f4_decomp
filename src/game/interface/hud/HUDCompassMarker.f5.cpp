// Functions of game/interface/hud/HUDCompassMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a78c80  game/interface/hud/HUDCompassMarker.cpp:29
// src: PC_PDB_2019 0x142a78c80: fCompMarkerY. One definition, two functions: its dynamic initializer 0x142a78c80 and its atexit
// destructor 0x142bc8350.
SettingT<INISettingCollection> fCompMarkerY("fCompMarkerY:Interface", -3.0f);

// @f4 0x142a78cf0  game/interface/hud/HUDCompassMarker.cpp:32
// src: PC_PDB_2019 0x142a78cf0: fCompassViewAngleMultiplier. One definition, two functions: its dynamic initializer 0x142a78cf0 and its atexit
// destructor 0x142bc8390.
SettingT<INISettingCollection> fCompassViewAngleMultiplier("fAestheticMaskTuningFactor:Interface", 1.15f);
