// Functions of bsshader/BSMeshCombinerUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x142b4ca20  bsshader/BSMeshCombinerUtility.cpp:8
namespace ns_init_bDisableComputeShaderOnCombinations {
// src: PC_PDB_2019 0x142b4ca20: bDisableComputeShaderOnCombinations. One definition, two functions: its dynamic initializer 0x142b4ca20 and its atexit
// destructor 0x142c09d50.
SettingT<INISettingCollection> bDisableComputeShaderOnCombinations("bDisableComputeShaderOnCombinations:General", false);
}   // namespace ns_init_bDisableComputeShaderOnCombinations

// @f4 0x142c09d50
// src: PC_PDB_2019 0x142b4ca20: bDisableComputeShaderOnCombinations. One definition, two functions: its dynamic initializer 0x142b4ca20 and its atexit
// destructor 0x142c09d50.
SettingT<INISettingCollection> bDisableComputeShaderOnCombinations("bDisableComputeShaderOnCombinations:General", false);
