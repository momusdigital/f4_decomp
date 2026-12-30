// Functions of bsdevices/BSGamepadDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142aed7d0  bsdevices/BSGamepadDevice.cpp:33
namespace ns_init_fLThumbDeadzoneMax_G {
// src: PC_PDB_2019 0x142aed7d0: fLThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed7d0 and its atexit
// destructor 0x142bfda50.
SettingT<INISettingCollection> fLThumbDeadzoneMax_G("fLThumbDeadzoneMax:Controls", 0.94f);
}   // namespace ns_init_fLThumbDeadzoneMax_G

// @f4 0x142aed840  bsdevices/BSGamepadDevice.cpp:28
namespace ns_init_fLThumbDeadzone_G {
// src: PC_PDB_2019 0x142aed840: fLThumbDeadzone_G. One definition, two functions: its dynamic initializer 0x142aed840 and its atexit
// destructor 0x142bfda90.
SettingT<INISettingCollection> fLThumbDeadzone_G("fLThumbDeadzone:Controls", 0.25f);
}   // namespace ns_init_fLThumbDeadzone_G

// @f4 0x142aed8b0  bsdevices/BSGamepadDevice.cpp:39
// src: PC_PDB_2019 0x142aed8b0: fRThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed8b0 and its atexit
// destructor 0x142bfdad0.
SettingT<INISettingCollection> fRThumbDeadzoneMax_G("fRThumbDeadzoneMax:Controls", 0.94f);

// @f4 0x142aedae0  bsdevices/BSGamepadDevice.cpp:54
namespace ns_init_uRepeatsUntilShort {
// src: PC_PDB_2019 0x142aedae0: uRepeatsUntilShort. One definition, two functions: its dynamic initializer 0x142aedae0 and its atexit
// destructor 0x142bfdc10.
SettingT<INISettingCollection> uRepeatsUntilShort("uRepeatsUntilShort:Controls", 1u);
}   // namespace ns_init_uRepeatsUntilShort

// @f4 0x142bfda10
// src: PC_PDB_2019 0x142aed760: fDirectionalDeadzone. One definition, two functions: its dynamic initializer 0x142aed760 and its atexit
// destructor 0x142bfda10.
SettingT<INISettingCollection> fDirectionalDeadzone("fDirectionalDeadzone:Controls", 0.5f);

// @f4 0x142bfda50
namespace ns_atexit_fLThumbDeadzoneMax_G {
// src: PC_PDB_2019 0x142aed7d0: fLThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed7d0 and its atexit
// destructor 0x142bfda50.
SettingT<INISettingCollection> fLThumbDeadzoneMax_G("fLThumbDeadzoneMax:Controls", 0.94f);
}   // namespace ns_atexit_fLThumbDeadzoneMax_G

// @f4 0x142bfda90
// src: PC_PDB_2019 0x142aed840: fLThumbDeadzone_G. One definition, two functions: its dynamic initializer 0x142aed840 and its atexit
// destructor 0x142bfda90.
SettingT<INISettingCollection> fLThumbDeadzone_G("fLThumbDeadzone:Controls", 0.25f);

// @f4 0x142bfdad0
namespace ns_atexit_fRThumbDeadzoneMax_G {
// src: PC_PDB_2019 0x142aed8b0: fRThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed8b0 and its atexit
// destructor 0x142bfdad0.
SettingT<INISettingCollection> fRThumbDeadzoneMax_G("fRThumbDeadzoneMax:Controls", 0.94f);
}   // namespace ns_atexit_fRThumbDeadzoneMax_G

// @f4 0x142bfdb10
// src: PC_PDB_2019 0x142aed920: fRThumbDeadzone_G. One definition, two functions: its dynamic initializer 0x142aed920 and its atexit
// destructor 0x142bfdb10.
SettingT<INISettingCollection> fRThumbDeadzone_G("fRThumbDeadzone:Controls", 0.25f);

// @f4 0x142bfdb50
// src: PC_PDB_2019 0x142aed990: fThumbstickRepeatLong. One definition, two functions: its dynamic initializer 0x142aed990 and its atexit
// destructor 0x142bfdb50.
SettingT<INISettingCollection> fThumbstickRepeatLong("fThumbstickRepeatLong:Controls", 0.5f);

// @f4 0x142bfdb90
// src: PC_PDB_2019 0x142aeda00: fThumbstickRepeatShort. One definition, two functions: its dynamic initializer 0x142aeda00 and its atexit
// destructor 0x142bfdb90.
SettingT<INISettingCollection> fThumbstickRepeatShort("fThumbstickRepeatShort:Controls", 0.1f);

// @f4 0x142bfdbd0
// src: PC_PDB_2019 0x142aeda70: fTriggerDeadzone_G. One definition, two functions: its dynamic initializer 0x142aeda70 and its atexit
// destructor 0x142bfdbd0.
SettingT<INISettingCollection> fTriggerDeadzone_G("fTriggerDeadzone:Controls", 0.05f);

// @f4 0x142bfdc10
// src: PC_PDB_2019 0x142aedae0: uRepeatsUntilShort. One definition, two functions: its dynamic initializer 0x142aedae0 and its atexit
// destructor 0x142bfdc10.
SettingT<INISettingCollection> uRepeatsUntilShort("uRepeatsUntilShort:Controls", 1u);
