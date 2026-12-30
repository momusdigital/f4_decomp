// Functions of shared/tesforms/objects/BGSHazard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429c16a0  shared/tesforms/objects/BGSHazard.cpp:65
// src: PC_PDB_2019 0x1429c16a0: fHazardDefaultTargetInterval. One definition, two functions: its dynamic initializer 0x1429c16a0 and its atexit
// destructor 0x142b62c60.
SettingT<GameSettingCollection> fHazardDefaultTargetInterval("fHazardDefaultTargetInterval", 0.25f);
