// Functions of bssystemutilities/BSSaveDataSystemUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x142b50850  bssystemutilities/BSSaveDataSystemUtility.cpp:13
namespace ns_init_iWarningMinimumDiskSpaceSize {
// src: PC_PDB_2019 0x142b50850: iWarningMinimumDiskSpaceSize. One definition, two functions: its dynamic initializer 0x142b50850 and its atexit
// destructor 0x142c0bd60.
SettingT<INISettingCollection> iWarningMinimumDiskSpaceSize("iWarningMinimumDiskSpaceSize:SaveGame", 26214400);
}   // namespace ns_init_iWarningMinimumDiskSpaceSize

// @f4 0x142c0bd60
// src: PC_PDB_2019 0x142b50850: iWarningMinimumDiskSpaceSize. One definition, two functions: its dynamic initializer 0x142b50850 and its atexit
// destructor 0x142c0bd60.
SettingT<INISettingCollection> iWarningMinimumDiskSpaceSize("iWarningMinimumDiskSpaceSize:SaveGame", 26214400);
