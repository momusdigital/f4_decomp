// Functions of bsshader/BSShaderManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4b070  bsshader/BSShaderManager.cpp:126
// src: PC_PDB_2019 0x142b4b070: fMipBias. One definition, two functions: its dynamic initializer 0x142b4b070 and its atexit
// destructor 0x142c08ca0.
SettingT<INISettingCollection> fMipBias("fMipBias:Display", 0.0f);

// @f4 0x142b4b0e0  bsshader/BSShaderManager.cpp:131
// src: PC_PDB_2019 0x142b4b0e0: fTessFactorMaxDistanceScale. One definition, two functions: its dynamic initializer 0x142b4b0e0 and its atexit
// destructor 0x142c08ce0.
SettingT<INIPrefSettingCollection> fTessFactorMaxDistanceScale("fTessFactorMaxDistanceScale:Display", 500.0f);

// @f4 0x142b4b150  bsshader/BSShaderManager.cpp:130
// src: PC_PDB_2019 0x142b4b150: fTessFactorMinDistanceScale. One definition, two functions: its dynamic initializer 0x142b4b150 and its atexit
// destructor 0x142c08d20.
SettingT<INIPrefSettingCollection> fTessFactorMinDistanceScale("fTessFactorMaxDistanceScale:Display", 100.0f);
