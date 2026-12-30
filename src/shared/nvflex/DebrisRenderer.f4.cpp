// Functions of shared/nvflex/DebrisRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429bd620  shared/nvflex/DebrisRenderer.cpp:26
namespace ns_init_bNVFlexDrawDebris {
// src: PC_PDB_2019 0x1429bd620: bNVFlexDrawDebris. One definition, two functions: its dynamic initializer 0x1429bd620 and its atexit
// destructor 0x142b60d30.
SettingT<INIPrefSettingCollection> bNVFlexDrawDebris("bNVFlexDrawDebris:NVFlex", true);
}   // namespace ns_init_bNVFlexDrawDebris

// @f4 0x1429bd680  shared/nvflex/DebrisRenderer.cpp:27
namespace ns_init_bNVFlexInstanceDebris {
// src: PC_PDB_2019 0x1429bd680: bNVFlexInstanceDebris. One definition, two functions: its dynamic initializer 0x1429bd680 and its atexit
// destructor 0x142b60d70.
SettingT<INIPrefSettingCollection> bNVFlexInstanceDebris("bNVFlexInstanceDebris:NVFlex", true);
}   // namespace ns_init_bNVFlexInstanceDebris

// @f4 0x142b60d30
// src: PC_PDB_2019 0x1429bd620: bNVFlexDrawDebris. One definition, two functions: its dynamic initializer 0x1429bd620 and its atexit
// destructor 0x142b60d30.
SettingT<INIPrefSettingCollection> bNVFlexDrawDebris("bNVFlexDrawDebris:NVFlex", true);

// @f4 0x142b60d70
namespace ns_atexit_bNVFlexInstanceDebris {
// src: PC_PDB_2019 0x1429bd680: bNVFlexInstanceDebris. One definition, two functions: its dynamic initializer 0x1429bd680 and its atexit
// destructor 0x142b60d70.
SettingT<INIPrefSettingCollection> bNVFlexInstanceDebris("bNVFlexInstanceDebris:NVFlex", true);
}   // namespace ns_atexit_bNVFlexInstanceDebris
