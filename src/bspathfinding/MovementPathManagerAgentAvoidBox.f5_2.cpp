// Functions of bspathfinding/MovementPathManagerAgentAvoidBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3ed60  bspathfinding/MovementPathManagerAgentAvoidBox.cpp:68
// src: PC_PDB_2019 0x142b3ed60: fDefaultAvoidBoxAvoidNodeRadiusSC. One definition, two functions: its dynamic initializer 0x142b3ed60 and its atexit
// destructor 0x142c03b90.
SettingT<INISettingCollection> fDefaultAvoidBoxAvoidNodeRadiusSC("fDefaultAvoidBoxAvoidNodeRadius:Pathfinding", 32.0f);

// @f4 0x142b3edf0  bspathfinding/MovementPathManagerAgentAvoidBox.cpp:70
// src: PC_PDB_2019 0x142b3edf0: fMaxDistanceToOpenDoor. One definition, two functions: its dynamic initializer 0x142b3edf0 and its atexit
// destructor 0x142c03bd0.
SettingT<INISettingCollection> fMaxDistanceToOpenDoor("fMaxDistanceToOpenDoor:Pathfinding", 150.0f);
