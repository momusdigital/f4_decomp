// Functions of bsshader/shaders/BSWaterShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4e390  bsshader/shaders/BSWaterShader.cpp:55
// src: PC_PDB_2019 0x142b4e390: fWaterBlurRatio. One definition, two functions: its dynamic initializer 0x142b4e390 and its atexit
// destructor 0x142c0aec0.
SettingT<INISettingCollection> fWaterBlurRatio("fWaterBlurRatio:Sslr", 0.9f);
