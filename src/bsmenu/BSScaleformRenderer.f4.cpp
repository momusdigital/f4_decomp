// Functions of bsmenu/BSScaleformRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b242e0  bsmenu/BSScaleformRenderer.cpp:20
namespace ns_init_bScaleformLargeCacheModeAllowed {
// src: PC_PDB_2019 0x142b242e0: bScaleformLargeCacheModeAllowed. One definition, two functions: its dynamic initializer 0x142b242e0 and its atexit
// destructor 0x142c01790.
SettingT<INISettingCollection> bScaleformLargeCacheModeAllowed("bScaleformLargeCacheModeAllowed:Interface", true);
}   // namespace ns_init_bScaleformLargeCacheModeAllowed

// @f4 0x142c01790
// src: PC_PDB_2019 0x142b242e0: bScaleformLargeCacheModeAllowed. One definition, two functions: its dynamic initializer 0x142b242e0 and its atexit
// destructor 0x142c01790.
SettingT<INISettingCollection> bScaleformLargeCacheModeAllowed("bScaleformLargeCacheModeAllowed:Interface", true);
