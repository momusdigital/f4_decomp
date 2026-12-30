// Functions of game/interface/hud/HUDComponentBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a78f50  game/interface/hud/HUDComponentBase.cpp:24
// src: PC_PDB_2019 0x142a78f50: fDefaultFadePerSecond. One definition, two functions: its dynamic initializer 0x142a78f50 and its atexit
// destructor 0x142bc8460.
SettingT<INISettingCollection> fDefaultFadePerSecond("fDefaultFadePerSecond:Interface", 1000.0f);
