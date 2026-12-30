// Functions of bspathfinding/BSPathManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b38e60  bspathfinding/BSPathManager.cpp:43
// src: PC_PDB_2019 0x142b38e60: fPathManagerDebugInfoWindowSC. One definition, two functions: its dynamic initializer 0x142b38e60 and its atexit
// destructor 0x142c02120.
SettingT<INISettingCollection> fPathManagerDebugInfoWindowSC("fPathManagerDebugInfoWindow:Pathfinding", 1.0f);
