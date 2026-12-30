// Functions of shared/ai/Package in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a62a00  shared/ai/Package.cpp:113
// src: PC_PDB_2019 0x142a62a00: fTargetSearchRadius. One definition, two functions: its dynamic initializer 0x142a62a00 and its atexit
// destructor 0x142bbc940.
SettingT<GameSettingCollection> fTargetSearchRadius("fTargetSearchRadius", 20000.0f);
