// Functions of bsshader/shaders/BSDFCompositeShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4d8f0  bsshader/shaders/BSDFCompositeShader.cpp:52
// src: PC_PDB_2019 0x142b4d8f0: fSSLRAngleThreshold. One definition, two functions: its dynamic initializer 0x142b4d8f0 and its atexit
// destructor 0x142c0a8c0.
SettingT<INISettingCollection> fSSLRAngleThreshold("fSSLRAngleThreshold:SSLR", 0.2f);

// @f4 0x142b4d960  bsshader/shaders/BSDFCompositeShader.cpp:51
// src: PC_PDB_2019 0x142b4d960: fSSLRBlendingPower. One definition, two functions: its dynamic initializer 0x142b4d960 and its atexit
// destructor 0x142c0a900.
SettingT<INISettingCollection> fSSLRBlendingPower("fSSLRBlendingPower:SSLR", 1.0f);

// @f4 0x142b4d9d0  bsshader/shaders/BSDFCompositeShader.cpp:53
// src: PC_PDB_2019 0x142b4d9d0: fSSLREdgeFadeFactor. One definition, two functions: its dynamic initializer 0x142b4d9d0 and its atexit
// destructor 0x142c0a940.
SettingT<INISettingCollection> fSSLREdgeFadeFactor("fSSLREdgeFadeFactor:SSLR", 0.2f);

// @f4 0x142b4da40  bsshader/shaders/BSDFCompositeShader.cpp:50
// src: PC_PDB_2019 0x142b4da40: fSSLRIntensity. One definition, two functions: its dynamic initializer 0x142b4da40 and its atexit
// destructor 0x142c0a980.
SettingT<INISettingCollection> fSSLRIntensity("fSSLRIntensity:SSLR", 1.0f);

// @f4 0x142b4dab0  bsshader/shaders/BSDFCompositeShader.cpp:57
// src: PC_PDB_2019 0x142b4dab0: fSSLRRayStepScale. One definition, two functions: its dynamic initializer 0x142b4dab0 and its atexit
// destructor 0x142c0a9c0.
SettingT<INISettingCollection> fSSLRRayStepScale("fSSLRRayStepScale:SSLR", 5.0f);

// @f4 0x142b4db20  bsshader/shaders/BSDFCompositeShader.cpp:55
// src: PC_PDB_2019 0x142b4db20: fSSLRVerticalAlignmentPower. One definition, two functions: its dynamic initializer 0x142b4db20 and its atexit
// destructor 0x142c0aa00.
SettingT<INISettingCollection> fSSLRVerticalAlignmentPower("fSSLRVerticalAlignmentPower:SSLR", 2.0f);

// @f4 0x142b4db90  bsshader/shaders/BSDFCompositeShader.cpp:54
// src: PC_PDB_2019 0x142b4db90: fSSLRVerticalBlurPower. One definition, two functions: its dynamic initializer 0x142b4db90 and its atexit
// destructor 0x142c0aa40.
SettingT<INISettingCollection> fSSLRVerticalBlurPower("fSSLRVerticalBlurPower:SSLR", 10.0f);

// @f4 0x142b4dc00  bsshader/shaders/BSDFCompositeShader.cpp:56
// src: PC_PDB_2019 0x142b4dc00: fSSLRVerticalStretchingPower. One definition, two functions: its dynamic initializer 0x142b4dc00 and its atexit
// destructor 0x142c0aa80.
SettingT<INISettingCollection> fSSLRVerticalStretchingPower("fSSLRVerticalStretchingPower:SSLR", 1.0f);

// @f4 0x142b4dc70  bsshader/shaders/BSDFCompositeShader.cpp:62
// src: PC_PDB_2019 0x142b4dc70: fSSSSS1stPersonDepthMultiplier. One definition, two functions: its dynamic initializer 0x142b4dc70 and its atexit
// destructor 0x142c0aac0.
SettingT<INISettingCollection> fSSSSS1stPersonDepthMultiplier("fSSSSS1stPersonDepthMultiplier:SSSSS", 9.0f);

// @f4 0x142b4dce0  bsshader/shaders/BSDFCompositeShader.cpp:61
// src: PC_PDB_2019 0x142b4dce0: fSSSSSDepthCorrection. One definition, two functions: its dynamic initializer 0x142b4dce0 and its atexit
// destructor 0x142c0ab00.
SettingT<INISettingCollection> fSSSSSDepthCorrection("fSSSSSDepthCorrection:SSSSS", 2.5f);

// @f4 0x142b4dd50  bsshader/shaders/BSDFCompositeShader.cpp:60
// src: PC_PDB_2019 0x142b4dd50: fSSSSSPower. One definition, two functions: its dynamic initializer 0x142b4dd50 and its atexit
// destructor 0x142c0ab40.
SettingT<INISettingCollection> fSSSSSPower("fSSSSSPower:SSSSS", 4.0f);
