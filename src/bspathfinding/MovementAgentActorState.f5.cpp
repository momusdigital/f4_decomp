// Functions of bspathfinding/MovementAgentActorState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3ac30  bspathfinding/MovementAgentActorState.cpp:42
// src: PC_PDB_2019 0x142b3ac30: fBackPedalAngle. One definition, two functions: its dynamic initializer 0x142b3ac30 and its atexit
// destructor 0x142c027d0.
SettingT<INISettingCollection> fBackPedalAngle("fBackPedalAngle:Pathfinding", 160.0f);
