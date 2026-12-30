// Functions of game/interface/menus/PauseMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a86aa0  game/interface/menus/PauseMenu.cpp:78
// src: PC_PDB_2019 0x142a86aa0: fLoadGameFadeSecs. One definition, two functions: its dynamic initializer 0x142a86aa0 and its atexit
// destructor 0x142bce4f0.
SettingT<INISettingCollection> fLoadGameFadeSecs("fLoadGameFadeSecs:General", 1.0f);
