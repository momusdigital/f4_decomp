// Functions of bsshader/ImageSpaceEffectDepthOfField in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4ffd0  bsshader/ImageSpaceEffectDepthOfField.cpp:32
// src: PC_PDB_2019 0x142b4ffd0: fRenderDepthMaxDepth. One definition, two functions: its dynamic initializer 0x142b4ffd0 and its atexit
// destructor 0x142c0ba30.
SettingT<INISettingCollection> fRenderDepthMaxDepth("fRenderDepthMaxDepth:Imagespace", 10000.0f);
