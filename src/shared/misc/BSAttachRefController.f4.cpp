// Functions of shared/misc/BSAttachRefController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429af930  shared/misc/BSAttachRefController.cpp:27
namespace ns_init_bUseAttachRefController {
// src: PC_PDB_2019 0x1429af930: bUseAttachRefController. One definition, two functions: its dynamic initializer 0x1429af930 and its atexit
// destructor 0x142b59b80.
SettingT<INISettingCollection> bUseAttachRefController("bUseAttachRefController:Animation", true);
}   // namespace ns_init_bUseAttachRefController

// @f4 0x142b59b80
// src: PC_PDB_2019 0x1429af930: bUseAttachRefController. One definition, two functions: its dynamic initializer 0x1429af930 and its atexit
// destructor 0x142b59b80.
SettingT<INISettingCollection> bUseAttachRefController("bUseAttachRefController:Animation", true);
