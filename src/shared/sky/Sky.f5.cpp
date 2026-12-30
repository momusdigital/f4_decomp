// Functions of shared/sky/Sky in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429da9d0  shared/sky/Sky.cpp:133
// src: PC_PDB_2019 0x1429da9d0: fAuroraFadeOutStart. One definition, two functions: its dynamic initializer 0x1429da9d0 and its atexit
// destructor 0x142b70d50.
SettingT<GameSettingCollection> fAuroraFadeOutStart("fAuroraFadeOutStart", 5.0f);

// @f4 0x1429dab60  shared/sky/Sky.cpp:94
// src: PC_PDB_2019 0x1429dab60: fMasserAngleFadeStart. One definition, two functions: its dynamic initializer 0x1429dab60 and its atexit
// destructor 0x142b70e10.
SettingT<GameSettingCollection> fMasserAngleFadeStart("fMasserAngleFadeStart", 5.0f);
