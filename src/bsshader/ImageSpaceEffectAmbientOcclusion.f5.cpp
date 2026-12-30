// Functions of bsshader/ImageSpaceEffectAmbientOcclusion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4d040  bsshader/ImageSpaceEffectAmbientOcclusion.cpp:22
// src: PC_PDB_2019 0x142b4d040: fAOBlurSigma. One definition, two functions: its dynamic initializer 0x142b4d040 and its atexit
// destructor 0x142c0a320.
SettingT<INISettingCollection> fAOBlurSigma("fAOBlurSigma:Display", 1.5f);

// @f4 0x142b4d0b0  bsshader/ImageSpaceEffectAmbientOcclusion.cpp:20
// src: PC_PDB_2019 0x142b4d0b0: fAOLightingStrength. One definition, two functions: its dynamic initializer 0x142b4d0b0 and its atexit
// destructor 0x142c0a360.
SettingT<INISettingCollection> fAOLightingStrength("fAOLightingStrength:Display", 1.0f);

// @f4 0x142b4d120  bsshader/ImageSpaceEffectAmbientOcclusion.cpp:21
// src: PC_PDB_2019 0x142b4d120: fAORadius. One definition, two functions: its dynamic initializer 0x142b4d120 and its atexit
// destructor 0x142c0a3a0.
SettingT<INISettingCollection> fAORadius("fAORadius:Display", 20.0f);
