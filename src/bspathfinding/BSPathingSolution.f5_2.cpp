// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b38c10  bspathfinding/BSPathingSolution.cpp:40
// src: PC_PDB_2019 0x142b38c10: fFindMaxSpeedMinParamIncrementPercentSC. One definition, two functions: its dynamic initializer 0x142b38c10 and its atexit
// destructor 0x142c02020.
SettingT<INISettingCollection> fFindMaxSpeedMinParamIncrementPercentSC("fFindMaxSpeedMinParamIncrementPercent:Pathfinding", 0.1f);
