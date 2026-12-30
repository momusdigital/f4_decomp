// Functions of shared/misc/BGSInteractionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429aecb0  shared/misc/BGSInteractionUtils.cpp:52
// src: PC_PDB_2019 0x1429aecb0: fFurnitureCurbHeightPerc. One definition, two functions: its dynamic initializer 0x1429aecb0 and its atexit
// destructor 0x142b594a0.
SettingT<GameSettingCollection> fFurnitureCurbHeightPerc("fFurnitureCurbHeightPerc", 0.1f);

// @f4 0x1429aed20  shared/misc/BGSInteractionUtils.cpp:51
// src: PC_PDB_2019 0x1429aed20: fFurnitureUprightAngle. One definition, two functions: its dynamic initializer 0x1429aed20 and its atexit
// destructor 0x142b594e0.
SettingT<GameSettingCollection> fFurnitureUprightAngle("fFurnitureUprightAngle", 10.0f);
