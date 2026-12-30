// Functions of game/interface/menus/MainMenu_ModManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a86380  game/interface/menus/MainMenu_ModManager.cpp:75
// src: PC_PDB_2019 0x142a86380: fEULATimeOutSeconds. One definition, two functions: its dynamic initializer 0x142a86380 and its atexit
// destructor 0x142bcdfb0.
SettingT<INISettingCollection> fEULATimeOutSeconds("fEULATimeOutSeconds:Bethesda.net", 30.0f);

// @f4 0x142a863f0  game/interface/menus/MainMenu_ModManager.cpp:79
// src: PC_PDB_2019 0x142a863f0: fModLimitVisibilityThreshold. One definition, two functions: its dynamic initializer 0x142a863f0 and its atexit
// destructor 0x142bcdff0.
SettingT<INISettingCollection> fModLimitVisibilityThreshold("fModLimitVisibilityThreshold:Bethesda.net", 0.85f);
