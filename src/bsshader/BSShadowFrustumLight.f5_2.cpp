// Functions of bsshader/BSShadowFrustumLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b501c0  bsshader/BSShadowFrustumLight.cpp:20
// src: PC_PDB_2019 0x142b501c0: focusShadowMapDoubleEveryXUnit. One definition, two functions: its dynamic initializer 0x142b501c0 and its atexit
// destructor 0x142c0bb80.
SettingT<INIPrefSettingCollection> focusShadowMapDoubleEveryXUnit("focusShadowMapDoubleEveryXUnit:Display", 450.0f);
