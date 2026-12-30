// Functions of shared/havok/FOCollisionListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429d90f0  shared/havok/FOCollisionListener.cpp:41
namespace ns_init_fMinSoundVel {
// src: PC_PDB_2019 0x1429d90f0: fMinSoundVel. One definition, two functions: its dynamic initializer 0x1429d90f0 and its atexit
// destructor 0x142b70150.
SettingT<INISettingCollection> fMinSoundVel("fMinSoundVel:Audio", 30.0f);
}   // namespace ns_init_fMinSoundVel

// @f4 0x142b70150
// src: PC_PDB_2019 0x1429d90f0: fMinSoundVel. One definition, two functions: its dynamic initializer 0x1429d90f0 and its atexit
// destructor 0x142b70150.
SettingT<INISettingCollection> fMinSoundVel("fMinSoundVel:Audio", 30.0f);
