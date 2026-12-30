// Functions of bspathfinding/MovementPlannerArbiter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3cdb0  bspathfinding/MovementPlannerArbiter.cpp:45
// src: PC_PDB_2019 0x142b3cdb0: fMaxCollisionTimeSC. One definition, two functions: its dynamic initializer 0x142b3cdb0 and its atexit
// destructor 0x142c03340.
SettingT<INISettingCollection> fMaxCollisionTimeSC("fMaxCollisionTime:Pathfinding", 1.0f);

// @f4 0x142b3ce20  bspathfinding/MovementPlannerArbiter.cpp:44
// src: PC_PDB_2019 0x142b3ce20: fMinCollisionTimeSC. One definition, two functions: its dynamic initializer 0x142b3ce20 and its atexit
// destructor 0x142c03380.
SettingT<INISettingCollection> fMinCollisionTimeSC("fMinCollisionTime:Pathfinding", 0.25f);

// @f4 0x142b3ce90  bspathfinding/MovementPlannerArbiter.cpp:47
// src: PC_PDB_2019 0x142b3ce90: fSlowDownMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3ce90 and its atexit
// destructor 0x142c033c0.
SettingT<INISettingCollection> fSlowDownMultiplierSC("fSlowDownMultiplier:Pathfinding", 0.5f);
