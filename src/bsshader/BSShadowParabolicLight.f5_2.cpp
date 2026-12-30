// Functions of bsshader/BSShadowParabolicLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b50240  bsshader/BSShadowParabolicLight.cpp:23
// src: PC_PDB_2019 0x142b50240: flocalShadowMapHalveEveryXUnit. One definition, two functions: its dynamic initializer 0x142b50240 and its atexit
// destructor 0x142c0bbd0.
SettingT<INIPrefSettingCollection> flocalShadowMapHalveEveryXUnit("flocalShadowMapHalveEveryXUnit:Display", 750.0f);
