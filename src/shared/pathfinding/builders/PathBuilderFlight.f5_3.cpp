// Functions of shared/pathfinding/builders/PathBuilderFlight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a66be0  shared/pathfinding/builders/PathBuilderFlight.cpp:44
// src: PC_PDB_2019 0x142a66be0: fFlightLandingSearchRadiusBaseDefault. One definition, two functions: its dynamic initializer 0x142a66be0 and its atexit
// destructor 0x142bbe7a0.
SettingT<INISettingCollection> fFlightLandingSearchRadiusBaseDefault("fFlightLandingSearchRadiusBaseDefault:Pathfinding", 550.0f);
