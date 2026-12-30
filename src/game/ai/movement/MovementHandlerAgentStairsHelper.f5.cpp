// Functions of game/ai/movement/MovementHandlerAgentStairsHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aaf550  game/ai/movement/MovementHandlerAgentStairsHelper.cpp:27
// src: PC_PDB_2019 0x142aaf550: fMinStairSpeedSC. One definition, two functions: its dynamic initializer 0x142aaf550 and its atexit
// destructor 0x142be5460.
SettingT<INISettingCollection> fMinStairSpeedSC("fMinStairSpeed:Pathfinding", 80.0f);
