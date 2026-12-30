// Functions of game/ai/camera/VATSCameraStates in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6f890  game/ai/camera/VATSCameraStates.cpp:36
// src: PC_PDB_2019 0x142a6f890: fVATSFOVSpring. One definition, two functions: its dynamic initializer 0x142a6f890 and its atexit
// destructor 0x142bc4130.
SettingT<INISettingCollection> fVATSFOVSpring("fVATSFOVSpring:VATS", 50.0f);

// @f4 0x142a6f900  game/ai/camera/VATSCameraStates.cpp:45
// src: PC_PDB_2019 0x142a6f900: fVATSLookAtExtentSpring. One definition, two functions: its dynamic initializer 0x142a6f900 and its atexit
// destructor 0x142bc4170.
SettingT<INISettingCollection> fVATSLookAtExtentSpring("fVATSLookAtExtentSpring:VATS", 10.0f);

// @f4 0x142a6f970  game/ai/camera/VATSCameraStates.cpp:42
// src: PC_PDB_2019 0x142a6f970: fVATSLookAtPositionSpring. One definition, two functions: its dynamic initializer 0x142a6f970 and its atexit
// destructor 0x142bc41b0.
SettingT<INISettingCollection> fVATSLookAtPositionSpring("fVATSLookAtPositionSpring:VATS", 10.0f);

// @f4 0x142a6f9e0  game/ai/camera/VATSCameraStates.cpp:39
// src: PC_PDB_2019 0x142a6f9e0: fVATSRotationSpring. One definition, two functions: its dynamic initializer 0x142a6f9e0 and its atexit
// destructor 0x142bc41f0.
SettingT<INISettingCollection> fVATSRotationSpring("fVATSRotationSpring:VATS", 120.0f);

// @f4 0x142a6fa50  game/ai/camera/VATSCameraStates.cpp:30
// src: PC_PDB_2019 0x142a6fa50: fVATSTargetSelectBorder. One definition, two functions: its dynamic initializer 0x142a6fa50 and its atexit
// destructor 0x142bc4230.
SettingT<INISettingCollection> fVATSTargetSelectBorder("fVATSTargetSelectBorder:VATS", 30.0f);

// @f4 0x142a6fac0  game/ai/camera/VATSCameraStates.cpp:33
// src: PC_PDB_2019 0x142a6fac0: fVATSTargetSelectMinFOVDegrees. One definition, two functions: its dynamic initializer 0x142a6fac0 and its atexit
// destructor 0x142bc4270.
SettingT<INISettingCollection> fVATSTargetSelectMinFOVDegrees("fVATSTargetSelectMinFOVDegrees:VATS", 5.0f);
