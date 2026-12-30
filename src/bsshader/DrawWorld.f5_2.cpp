// Functions of bsshader/DrawWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4c280  bsshader/DrawWorld.cpp:170
// src: PC_PDB_2019 0x142b4c280: fBlendSplitDirShadow. One definition, two functions: its dynamic initializer 0x142b4c280 and its atexit
// destructor 0x142c097d0.
SettingT<INIPrefSettingCollection> fBlendSplitDirShadow("fBlendSplitDirShadow:Display", 100.0f);
