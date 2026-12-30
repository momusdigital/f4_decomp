// Functions of bsdevices/pc/BSPCMouseDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142aedb40  bsdevices/pc/BSPCMouseDevice.cpp:17
namespace ns_init_bBackgroundMouse_G {
// src: PC_PDB_2019 0x142aedb40: bBackgroundMouse_G. One definition, two functions: its dynamic initializer 0x142aedb40 and its atexit
// destructor 0x142bfdc50.
SettingT<INISettingCollection> bBackgroundMouse_G("bBackgroundMouse:Controls", false);
}   // namespace ns_init_bBackgroundMouse_G

// @f4 0x142bfdc50
// src: PC_PDB_2019 0x142aedb40: bBackgroundMouse_G. One definition, two functions: its dynamic initializer 0x142aedb40 and its atexit
// destructor 0x142bfdc50.
SettingT<INISettingCollection> bBackgroundMouse_G("bBackgroundMouse:Controls", false);
