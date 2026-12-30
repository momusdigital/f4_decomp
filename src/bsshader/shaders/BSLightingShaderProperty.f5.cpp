// Functions of bsshader/shaders/BSLightingShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b49d90  bsshader/shaders/BSLightingShaderProperty.cpp:59
// src: PC_PDB_2019 0x142b49d90: fDefaultDecalLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b49d90 and its atexit
// destructor 0x142c080f0.
SettingT<INISettingCollection> fDefaultDecalLODFadeEnd("fDecalLODFadeEnd:LightingShader", 0.06f);

// @f4 0x142b49e00  bsshader/shaders/BSLightingShaderProperty.cpp:58
// src: PC_PDB_2019 0x142b49e00: fDefaultDecalLODFadeStart. One definition, two functions: its dynamic initializer 0x142b49e00 and its atexit
// destructor 0x142c08130.
SettingT<INISettingCollection> fDefaultDecalLODFadeStart("fDecalLODFadeStart:LightingShader", 0.05f);

// @f4 0x142b49e70  bsshader/shaders/BSLightingShaderProperty.cpp:57
// src: PC_PDB_2019 0x142b49e70: fDefaultEnvmapLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b49e70 and its atexit
// destructor 0x142c08170.
SettingT<INISettingCollection> fDefaultEnvmapLODFadeEnd("fEnvmapLODFadeEnd:LightingShader", 0.1f);

// @f4 0x142b49ee0  bsshader/shaders/BSLightingShaderProperty.cpp:56
// src: PC_PDB_2019 0x142b49ee0: fDefaultEnvmapLODFadeStart. One definition, two functions: its dynamic initializer 0x142b49ee0 and its atexit
// destructor 0x142c081b0.
SettingT<INISettingCollection> fDefaultEnvmapLODFadeStart("fEnvmapLODFadeStart:LightingShader", 0.09f);

// @f4 0x142b49f50  bsshader/shaders/BSLightingShaderProperty.cpp:62
// src: PC_PDB_2019 0x142b49f50: fDefaultEyeEnvmapLODEnd. One definition, two functions: its dynamic initializer 0x142b49f50 and its atexit
// destructor 0x142c081f0.
SettingT<INISettingCollection> fDefaultEyeEnvmapLODEnd("fEyeEnvmapLODEnd:LightingShader", 0.05f);

// @f4 0x142b49fc0  bsshader/shaders/BSLightingShaderProperty.cpp:61
// src: PC_PDB_2019 0x142b49fc0: fDefaultRefractionLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b49fc0 and its atexit
// destructor 0x142c08230.
SettingT<INISettingCollection> fDefaultRefractionLODFadeEnd("fRefractionLODFadeEnd:LightingShader", 0.03f);

// @f4 0x142b4a030  bsshader/shaders/BSLightingShaderProperty.cpp:60
// src: PC_PDB_2019 0x142b4a030: fDefaultRefractionLODFadeStart. One definition, two functions: its dynamic initializer 0x142b4a030 and its atexit
// destructor 0x142c08270.
SettingT<INISettingCollection> fDefaultRefractionLODFadeStart("fRefractionLODFadeStart:LightingShader", 0.025f);

// @f4 0x142b4a0a0  bsshader/shaders/BSLightingShaderProperty.cpp:55
// src: PC_PDB_2019 0x142b4a0a0: fDefaultSpecularLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b4a0a0 and its atexit
// destructor 0x142c082b0.
SettingT<INISettingCollection> fDefaultSpecularLODFadeEnd("fSpecularLODFadeEnd:LightingShader", 0.1f);

// @f4 0x142b4a110  bsshader/shaders/BSLightingShaderProperty.cpp:54
// src: PC_PDB_2019 0x142b4a110: fDefaultSpecularLODFadeStart. One definition, two functions: its dynamic initializer 0x142b4a110 and its atexit
// destructor 0x142c082f0.
SettingT<INISettingCollection> fDefaultSpecularLODFadeStart("fSpecularLODFadeStart:LightingShader", 0.09f);

// @f4 0x142b4a180  bsshader/shaders/BSLightingShaderProperty.cpp:70
// src: PC_PDB_2019 0x142b4a180: fDrySpeed. One definition, two functions: its dynamic initializer 0x142b4a180 and its atexit
// destructor 0x142c08330.
SettingT<INISettingCollection> fDrySpeed("fDrySpeed:LightingShader", 0.02f);

// @f4 0x142b4a1f0  bsshader/shaders/BSLightingShaderProperty.cpp:74
// src: PC_PDB_2019 0x142b4a1f0: fHairPrimSpecPow. One definition, two functions: its dynamic initializer 0x142b4a1f0 and its atexit
// destructor 0x142c08370.
SettingT<INISettingCollection> fHairPrimSpecPow("fHairPrimSpecPow:HairLighting", 125.0f);

// @f4 0x142b4a260  bsshader/shaders/BSLightingShaderProperty.cpp:73
// src: PC_PDB_2019 0x142b4a260: fHairPrimSpecScale. One definition, two functions: its dynamic initializer 0x142b4a260 and its atexit
// destructor 0x142c083b0.
SettingT<INISettingCollection> fHairPrimSpecScale("fHairPrimSpecScale:HairLighting", 0.02f);

// @f4 0x142b4a2d0  bsshader/shaders/BSLightingShaderProperty.cpp:75
// src: PC_PDB_2019 0x142b4a2d0: fHairPrimSpecShift. One definition, two functions: its dynamic initializer 0x142b4a2d0 and its atexit
// destructor 0x142c083f0.
SettingT<INISettingCollection> fHairPrimSpecShift("fHairPrimSpecShift:HairLighting", 0.36f);

// @f4 0x142b4a340  bsshader/shaders/BSLightingShaderProperty.cpp:77
// src: PC_PDB_2019 0x142b4a340: fHairSecSpecPow. One definition, two functions: its dynamic initializer 0x142b4a340 and its atexit
// destructor 0x142c08430.
SettingT<INISettingCollection> fHairSecSpecPow("fHairSecSpecPow:HairLighting", 160.0f);

// @f4 0x142b4a3b0  bsshader/shaders/BSLightingShaderProperty.cpp:76
// src: PC_PDB_2019 0x142b4a3b0: fHairSecSpecScale. One definition, two functions: its dynamic initializer 0x142b4a3b0 and its atexit
// destructor 0x142c08470.
SettingT<INISettingCollection> fHairSecSpecScale("fHairSecSpecScale:HairLighting", 1.2f);

// @f4 0x142b4a420  bsshader/shaders/BSLightingShaderProperty.cpp:78
// src: PC_PDB_2019 0x142b4a420: fHairSecSpecShift. One definition, two functions: its dynamic initializer 0x142b4a420 and its atexit
// destructor 0x142c084b0.
SettingT<INISettingCollection> fHairSecSpecShift("fHairSecSpecShift:HairLighting", -0.4f);

// @f4 0x142b4a490  bsshader/shaders/BSLightingShaderProperty.cpp:69
// src: PC_PDB_2019 0x142b4a490: fWetSpeed. One definition, two functions: its dynamic initializer 0x142b4a490 and its atexit
// destructor 0x142c084f0.
SettingT<INISettingCollection> fWetSpeed("fWetSpeed:LightingShader", 0.03f);
