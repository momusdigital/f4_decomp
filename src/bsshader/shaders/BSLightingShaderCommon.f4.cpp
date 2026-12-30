// Functions of bsshader/shaders/BSLightingShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142b4f970  bsshader/shaders/BSLightingShaderCommon.cpp:27
namespace ns_init_bCompileOnRender {
// src: PC_PDB_2019 0x142b4f970: bCompileOnRender. One definition, two functions: its dynamic initializer 0x142b4f970 and its atexit
// destructor 0x142c0b730.
SettingT<INISettingCollection> bCompileOnRender("bCompileOnRender:Display", true);
}   // namespace ns_init_bCompileOnRender

// @f4 0x142b4f9d0  bsshader/shaders/BSLightingShaderCommon.cpp:26
namespace ns_init_bSimpleLightingMode {
// src: PC_PDB_2019 0x142b4f9d0: bSimpleLightingMode. One definition, two functions: its dynamic initializer 0x142b4f9d0 and its atexit
// destructor 0x142c0b770.
SettingT<INISettingCollection> bSimpleLightingMode("bSimpleLighting:Display", false);
}   // namespace ns_init_bSimpleLightingMode

// @f4 0x142c0b730
// src: PC_PDB_2019 0x142b4f970: bCompileOnRender. One definition, two functions: its dynamic initializer 0x142b4f970 and its atexit
// destructor 0x142c0b730.
SettingT<INISettingCollection> bCompileOnRender("bCompileOnRender:Display", true);

// @f4 0x142c0b770
namespace ns_atexit_bSimpleLightingMode {
// src: PC_PDB_2019 0x142b4f9d0: bSimpleLightingMode. One definition, two functions: its dynamic initializer 0x142b4f9d0 and its atexit
// destructor 0x142c0b770.
SettingT<INISettingCollection> bSimpleLightingMode("bSimpleLighting:Display", false);
}   // namespace ns_atexit_bSimpleLightingMode
