// Functions of bsshader/shaders/BSImagespaceShaderLensFlare in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4b710  bsshader/shaders/BSImagespaceShaderLensFlare.cpp:36
// src: PC_PDB_2019 0x142b4b710: fLensFlareFalloffRange. One definition, two functions: its dynamic initializer 0x142b4b710 and its atexit
// destructor 0x142c090d0.
SettingT<INISettingCollection> fLensFlareFalloffRange("fLensFlareFalloffRange:ImageSpace", 256.0f);
