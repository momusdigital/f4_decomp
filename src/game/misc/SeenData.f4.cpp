// Functions of game/misc/SeenData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa3b40  game/misc/SeenData.cpp:36
namespace ns_init_iNumBitsForFullySeen {
// src: PC_PDB_2019 0x142aa3b40: iNumBitsForFullySeen. One definition, two functions: its dynamic initializer 0x142aa3b40 and its atexit
// destructor 0x142bdc620.
SettingT<INISettingCollection> iNumBitsForFullySeen("iNumBitsForFullySeen:General", 248);
}   // namespace ns_init_iNumBitsForFullySeen

// @f4 0x142bdc620
// src: PC_PDB_2019 0x142aa3b40: iNumBitsForFullySeen. One definition, two functions: its dynamic initializer 0x142aa3b40 and its atexit
// destructor 0x142bdc620.
SettingT<INISettingCollection> iNumBitsForFullySeen("iNumBitsForFullySeen:General", 248);
