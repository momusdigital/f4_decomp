// Functions of bsshader/ImageSpaceEffectScalableAmbientObscurance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4d4a0  bsshader/ImageSpaceEffectScalableAmbientObscurance.cpp:25
// src: PC_PDB_2019 0x142b4d4a0: fSAOBias. One definition, two functions: its dynamic initializer 0x142b4d4a0 and its atexit
// destructor 0x142c0a630.
SettingT<INISettingCollection> fSAOBias("fSAOBias:Display", 0.6f);

// @f4 0x142b4d510  bsshader/ImageSpaceEffectScalableAmbientObscurance.cpp:23
// src: PC_PDB_2019 0x142b4d510: fSAOIntensity. One definition, two functions: its dynamic initializer 0x142b4d510 and its atexit
// destructor 0x142c0a670.
SettingT<INISettingCollection> fSAOIntensity("fSAOIntensity:Display", 7.1f);

// @f4 0x142b4d580  bsshader/ImageSpaceEffectScalableAmbientObscurance.cpp:24
// src: PC_PDB_2019 0x142b4d580: fSAORadius. One definition, two functions: its dynamic initializer 0x142b4d580 and its atexit
// destructor 0x142c0a6b0.
SettingT<INISettingCollection> fSAORadius("fSAORadius:Display", 108.2f);
