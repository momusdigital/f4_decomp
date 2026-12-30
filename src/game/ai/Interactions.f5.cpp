// Functions of game/ai/Interactions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa9930  game/ai/Interactions.cpp:32
// src: PC_PDB_2019 0x142aa9930: fHorseControlsDampenTimeMultiplierS. One definition, two functions: its dynamic initializer 0x142aa9930 and its atexit
// destructor 0x142be01c0.
SettingT<INISettingCollection> fHorseControlsDampenTimeMultiplierS("fHorseControlsDampenTimeMultiplier:Controls", 10.0f);
