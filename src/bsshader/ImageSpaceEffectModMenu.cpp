// Functions of bsshader/ImageSpaceEffectModMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4e550  bsshader/ImageSpaceEffectModMenu.cpp:22
// src: PC_PDB_2019 0x142b4e550: fModMenuEffectColorB. One definition, two functions: its dynamic initializer 0x142b4e550 and its atexit
// destructor 0x142c0afd0.
SettingT<INIPrefSettingCollection> fModMenuEffectColorB("fModMenuEffectColorB:VATS", 0.42f);

// @f4 0x142b4e5c0  bsshader/ImageSpaceEffectModMenu.cpp:21
// src: PC_PDB_2019 0x142b4e5c0: fModMenuEffectColorG. One definition, two functions: its dynamic initializer 0x142b4e5c0 and its atexit
// destructor 0x142c0b010.
SettingT<INIPrefSettingCollection> fModMenuEffectColorG("fModMenuEffectColorG:VATS", 0.99f);

// @f4 0x142b4e630  bsshader/ImageSpaceEffectModMenu.cpp:20
// src: PC_PDB_2019 0x142b4e630: fModMenuEffectColorR. One definition, two functions: its dynamic initializer 0x142b4e630 and its atexit
// destructor 0x142c0b050.
SettingT<INIPrefSettingCollection> fModMenuEffectColorR("fModMenuEffectColorR:VATS", 0.49f);

// @f4 0x142b4e6a0  bsshader/ImageSpaceEffectModMenu.cpp:25
// src: PC_PDB_2019 0x142b4e6a0: fModMenuEffectHighlightColorB. One definition, two functions: its dynamic initializer 0x142b4e6a0 and its atexit
// destructor 0x142c0b090.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorB("fModMenuEffectHighlightColorB:VATS", 0.0824f);

// @f4 0x142b4e710  bsshader/ImageSpaceEffectModMenu.cpp:24
// src: PC_PDB_2019 0x142b4e710: fModMenuEffectHighlightColorG. One definition, two functions: its dynamic initializer 0x142b4e710 and its atexit
// destructor 0x142c0b0d0.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorG("fModMenuEffectHighlightColorG:VATS", 1.0f);

// @f4 0x142b4e780  bsshader/ImageSpaceEffectModMenu.cpp:23
// src: PC_PDB_2019 0x142b4e780: fModMenuEffectHighlightColorR. One definition, two functions: its dynamic initializer 0x142b4e780 and its atexit
// destructor 0x142c0b110.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorR("fModMenuEffectHighlightColorR:VATS", 0.0706f);

// @f4 0x142b4e7f0  bsshader/ImageSpaceEffectModMenu.cpp:31
// src: PC_PDB_2019 0x142b4e7f0: fModMenuEffectHighlightPAColorB. One definition, two functions: its dynamic initializer 0x142b4e7f0 and its atexit
// destructor 0x142c0b150.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightPAColorB("fModMenuEffectHighlightPAColorB:VATS", 0.41f);

// @f4 0x142b4e860  bsshader/ImageSpaceEffectModMenu.cpp:30
// src: PC_PDB_2019 0x142b4e860: fModMenuEffectHighlightPAColorG. One definition, two functions: its dynamic initializer 0x142b4e860 and its atexit
// destructor 0x142c0b190.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightPAColorG("fModMenuEffectHighlightPAColorG:VATS", 0.82f);

// @f4 0x142b4e8d0  bsshader/ImageSpaceEffectModMenu.cpp:29
// src: PC_PDB_2019 0x142b4e8d0: fModMenuEffectHighlightPAColorR. One definition, two functions: its dynamic initializer 0x142b4e8d0 and its atexit
// destructor 0x142c0b1d0.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightPAColorR("fModMenuEffectHighlightPAColorR:VATS", 1.0f);

// @f4 0x142b4e940  bsshader/ImageSpaceEffectModMenu.cpp:28
// src: PC_PDB_2019 0x142b4e940: fModMenuEffectPAColorB. One definition, two functions: its dynamic initializer 0x142b4e940 and its atexit
// destructor 0x142c0b210.
SettingT<INIPrefSettingCollection> fModMenuEffectPAColorB("fModMenuEffectPAColorB:VATS", 0.41f);

// @f4 0x142b4e9b0  bsshader/ImageSpaceEffectModMenu.cpp:27
// src: PC_PDB_2019 0x142b4e9b0: fModMenuEffectPAColorG. One definition, two functions: its dynamic initializer 0x142b4e9b0 and its atexit
// destructor 0x142c0b250.
SettingT<INIPrefSettingCollection> fModMenuEffectPAColorG("fModMenuEffectPAColorG:VATS", 0.82f);

// @f4 0x142b4ea20  bsshader/ImageSpaceEffectModMenu.cpp:26
// src: PC_PDB_2019 0x142b4ea20: fModMenuEffectPAColorR. One definition, two functions: its dynamic initializer 0x142b4ea20 and its atexit
// destructor 0x142c0b290.
SettingT<INIPrefSettingCollection> fModMenuEffectPAColorR("fModMenuEffectPAColorR:VATS", 1.0f);

// @f4 0x142b4ea90  bsshader/ImageSpaceEffectModMenu.cpp:19
// src: PC_PDB_2019 0x142b4ea90: fModMenuEffectScanlineFrequency. One definition, two functions: its dynamic initializer 0x142b4ea90 and its atexit
// destructor 0x142c0b2d0.
SettingT<INISettingCollection> fModMenuEffectScanlineFrequency("fModMenuEffectScanlineFrequency:VATS", 180.0f);
