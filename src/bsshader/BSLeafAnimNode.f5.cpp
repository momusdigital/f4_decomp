// Functions of bsshader/BSLeafAnimNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4aba0  bsshader/BSLeafAnimNode.cpp:15
// src: PC_PDB_2019 0x142b4aba0: fDefaultLeafAmplitudeRef. One definition, two functions: its dynamic initializer 0x142b4aba0 and its atexit
// destructor 0x142c08910.
SettingT<INISettingCollection> fDefaultLeafAmplitudeRef("fDefaultLeafAmplitudeRef:Graphics", 10.0f);

// @f4 0x142b4ac10  bsshader/BSLeafAnimNode.cpp:16
// src: PC_PDB_2019 0x142b4ac10: fDefaultLeafFrequency. One definition, two functions: its dynamic initializer 0x142b4ac10 and its atexit
// destructor 0x142c08950.
SettingT<INISettingCollection> fDefaultLeafFrequency("fDefaultLeafFrequency:Graphics", 4.0f);
