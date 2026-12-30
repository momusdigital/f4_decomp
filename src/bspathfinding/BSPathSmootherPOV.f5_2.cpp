// Functions of bspathfinding/BSPathSmootherPOV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b392c0  bspathfinding/BSPathSmootherPOV.cpp:25
// src: PC_PDB_2019 0x142b392c0: fPOVSmootherAvoidNodeCost. One definition, two functions: its dynamic initializer 0x142b392c0 and its atexit
// destructor 0x142c021e0.
SettingT<INISettingCollection> fPOVSmootherAvoidNodeCost("fPOVSmootherAvoidNodeCost:Pathfinding", 7.0f);
