// Functions of bsshader/ImageSpaceEffectVatsTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4bcf0  bsshader/ImageSpaceEffectVatsTarget.cpp:18
// src: PC_PDB_2019 0x142b4bcf0: fVatsEffectScanlineFrequency. One definition, two functions: its dynamic initializer 0x142b4bcf0 and its atexit
// destructor 0x142c09430.
SettingT<INISettingCollection> fVatsEffectScanlineFrequency("fVatsEffectScanlineFrequency:VATS", 180.0f);
