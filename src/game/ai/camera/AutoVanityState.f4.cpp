// Functions of game/ai/camera/AutoVanityState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac2870  game/ai/camera/AutoVanityState.cpp:26
namespace ns_init_fVertibirdAutoVanityZoom_G {
// src: PC_PDB_2019 0x142ac2870: fVertibirdAutoVanityZoom_G. One definition, two functions: its dynamic initializer 0x142ac2870 and its atexit
// destructor 0x142bee560.
SettingT<INISettingCollection> fVertibirdAutoVanityZoom_G("fVertibirdAutoVanityZoom:Camera", 975.0f);
}   // namespace ns_init_fVertibirdAutoVanityZoom_G

// @f4 0x142bee4e0
// src: PC_PDB_2019 0x142ac2710: fAutoVanityIncrement_G. One definition, two functions: its dynamic initializer 0x142ac2710 and its atexit
// destructor 0x142bee4e0.
SettingT<INISettingCollection> fAutoVanityIncrement_G("fAutoVanityIncrement:Camera", 0.3f);

// @f4 0x142bee520
// src: PC_PDB_2019 0x142ac27a0: fDefaultAutoVanityZoom_G. One definition, two functions: its dynamic initializer 0x142ac27a0 and its atexit
// destructor 0x142bee520.
SettingT<INISettingCollection> fDefaultAutoVanityZoom_G("fDefaultAutoVanityZoom:Camera", 300.0f);

// @f4 0x142bee560
// src: PC_PDB_2019 0x142ac2870: fVertibirdAutoVanityZoom_G. One definition, two functions: its dynamic initializer 0x142ac2870 and its atexit
// destructor 0x142bee560.
SettingT<INISettingCollection> fVertibirdAutoVanityZoom_G("fVertibirdAutoVanityZoom:Camera", 975.0f);
