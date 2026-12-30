// Functions of bspathfinding/MovementTweenerAgentFixedDelta in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3a500  bspathfinding/MovementTweenerAgentFixedDelta.cpp:44
// src: PC_PDB_2019 0x142b3a500: fTweenerAnimDurationOffsetS. One definition, two functions: its dynamic initializer 0x142b3a500 and its atexit
// destructor 0x142c02670.
SettingT<INISettingCollection> fTweenerAnimDurationOffsetS("fTweenerAnimDurationOffset:Pathfinding", 0.1f);
