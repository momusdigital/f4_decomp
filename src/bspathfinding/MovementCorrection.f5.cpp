// Functions of bspathfinding/MovementCorrection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3c640  bspathfinding/MovementCorrection.cpp:34
// src: PC_PDB_2019 0x142b3c640: fTweeningMaxPercentSpeedDeltaSC. One definition, two functions: its dynamic initializer 0x142b3c640 and its atexit
// destructor 0x142c031a0.
SettingT<INISettingCollection> fTweeningMaxPercentSpeedDeltaSC("fTweeningMaxPercentSpeedDelta:Pathfinding", 0.2f);
