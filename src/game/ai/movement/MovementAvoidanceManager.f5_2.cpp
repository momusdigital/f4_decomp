// Functions of game/ai/movement/MovementAvoidanceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aae680  game/ai/movement/MovementAvoidanceManager.cpp:40
// src: PC_PDB_2019 0x142aae680: fActorAvoidanceDialogRadiusMult. One definition, two functions: its dynamic initializer 0x142aae680 and its atexit
// destructor 0x142be5050.
SettingT<INISettingCollection> fActorAvoidanceDialogRadiusMult("fActorAvoidanceDialogRadiusMult:Pathing", 2.0f);
