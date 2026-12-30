// Functions of bsshader/NVGodrays in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4dde0  bsshader/NVGodrays.cpp:45
namespace ns_init_bNVGodraysEnable {
// src: PC_PDB_2019 0x142b4dde0: bNVGodraysEnable. One definition, two functions: its dynamic initializer 0x142b4dde0 and its atexit
// destructor 0x142c0ab90.
SettingT<INIPrefSettingCollection> bNVGodraysEnable("bVolumetricLightingEnable:Display", true);
}   // namespace ns_init_bNVGodraysEnable

// @f4 0x142b4de40  bsshader/NVGodrays.cpp:46
namespace ns_init_iNVGodraysQuality {
// src: PC_PDB_2019 0x142b4de40: iNVGodraysQuality. One definition, two functions: its dynamic initializer 0x142b4de40 and its atexit
// destructor 0x142c0abd0.
SettingT<INIPrefSettingCollection> iNVGodraysQuality("iVolumetricLightingQuality:Display", 0);
}   // namespace ns_init_iNVGodraysQuality

// @f4 0x142c0ab90
// src: PC_PDB_2019 0x142b4dde0: bNVGodraysEnable. One definition, two functions: its dynamic initializer 0x142b4dde0 and its atexit
// destructor 0x142c0ab90.
SettingT<INIPrefSettingCollection> bNVGodraysEnable("bVolumetricLightingEnable:Display", true);

// @f4 0x142c0abd0
namespace ns_atexit_iNVGodraysQuality {
// src: PC_PDB_2019 0x142b4de40: iNVGodraysQuality. One definition, two functions: its dynamic initializer 0x142b4de40 and its atexit
// destructor 0x142c0abd0.
SettingT<INIPrefSettingCollection> iNVGodraysQuality("iVolumetricLightingQuality:Display", 0);
}   // namespace ns_atexit_iNVGodraysQuality
