// Functions of game/interface/menus/LevelUpMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a84920  game/interface/menus/LevelUpMenu.cpp:50
// src: PC_PDB_2019 0x142a84920: fPipboyGridMoveSpeed. One definition, two functions: its dynamic initializer 0x142a84920 and its atexit
// destructor 0x142bcc860.
SettingT<INISettingCollection> fPipboyGridMoveSpeed("fPipboyGridMoveSpeed:Pipboy", 600.0f);

// @f4 0x142a84a00  game/interface/menus/LevelUpMenu.cpp:52
// src: PC_PDB_2019 0x142a84a00: fPipboyGridZoomWheelSpeed. One definition, two functions: its dynamic initializer 0x142a84a00 and its atexit
// destructor 0x142bcc8e0.
SettingT<INISettingCollection> fPipboyGridZoomWheelSpeed("fPipboyGridZoomWheelSpeed:Pipboy", 2.0f);
