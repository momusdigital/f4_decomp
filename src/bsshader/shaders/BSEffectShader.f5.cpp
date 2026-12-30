// Functions of bsshader/shaders/BSEffectShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4e250  bsshader/shaders/BSEffectShader.cpp:49
// src: PC_PDB_2019 0x142b4e250: fPipboyScreenGlassDepth_PowerArmor. One definition, two functions: its dynamic initializer 0x142b4e250 and its atexit
// destructor 0x142c0ae20.
SettingT<INISettingCollection> fPipboyScreenGlassDepth_PowerArmor("fPipboyScreenGlassDepth_PowerArmor:Display", 0.0f);

// @f4 0x142b4e2c0  bsshader/shaders/BSEffectShader.cpp:50
// src: PC_PDB_2019 0x142b4e2c0: fPipboyScreenGlassRefractStrength_PowerArmor. One definition, two functions: its dynamic initializer 0x142b4e2c0 and its atexit
// destructor 0x142c0ae60.
SettingT<INISettingCollection> fPipboyScreenGlassRefractStrength_PowerArmor("fPipboyScreenRefractionStrength_PowerArmor:Display", 0.0f);
