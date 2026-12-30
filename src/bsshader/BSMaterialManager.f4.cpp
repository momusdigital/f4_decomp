// Functions of bsshader/BSMaterialManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x142b4caa0  bsshader/BSMaterialManager.cpp:20
namespace ns_init_bWarnOnMaterialCollisions {
// src: PC_PDB_2019 0x142b4caa0: bWarnOnMaterialCollisions. One definition, two functions: its dynamic initializer 0x142b4caa0 and its atexit
// destructor 0x142c09dc0.
SettingT<INISettingCollection> bWarnOnMaterialCollisions("bWarnOnMaterialCollisions:General", false);
}   // namespace ns_init_bWarnOnMaterialCollisions

// @f4 0x142c09dc0
// src: PC_PDB_2019 0x142b4caa0: bWarnOnMaterialCollisions. One definition, two functions: its dynamic initializer 0x142b4caa0 and its atexit
// destructor 0x142c09dc0.
SettingT<INISettingCollection> bWarnOnMaterialCollisions("bWarnOnMaterialCollisions:General", false);
