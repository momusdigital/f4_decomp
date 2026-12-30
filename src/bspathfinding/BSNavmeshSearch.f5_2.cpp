// Functions of bspathfinding/BSNavmeshSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3b830  bspathfinding/BSNavmeshSearch.cpp:45
// src: PC_PDB_2019 0x142b3b830: fMaxFitnessMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b830 and its atexit
// destructor 0x142c02cb0.
SettingT<INISettingCollection> fMaxFitnessMultiplierSC("fMaxFitnessMultiplier:Pathfinding", 2.0f);
