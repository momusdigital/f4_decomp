// Functions of shared/misc/BGSDecalManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429adf60  shared/misc/BGSDecalManager.cpp:117
// src: PC_PDB_2019 0x1429adf60: fSprayDecalsGravity. One definition, two functions: its dynamic initializer 0x1429adf60 and its atexit
// destructor 0x142b58d40.
SettingT<GameSettingCollection> fSprayDecalsGravity("fSprayDecalsGravity", 128.0f);
