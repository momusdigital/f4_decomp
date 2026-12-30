// Functions of game/interface/hud/HUDSubtitleText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a817d0  game/interface/hud/HUDSubtitleText.cpp:26
// src: PC_PDB_2019 0x142a817d0: fMaxSubtitleWidth. One definition, two functions: its dynamic initializer 0x142a817d0 and its atexit
// destructor 0x142bcb160.
SettingT<INISettingCollection> fMaxSubtitleWidth("fMaxSubtitleWidth:Interface", 1000.0f);
