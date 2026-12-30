// Functions of bsshader/shaders/BSDFLightShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142b4fa90  bsshader/shaders/BSDFLightShader.cpp:43
namespace ns_init_uiOrthoShadowFilter {
// src: PC_PDB_2019 0x142b4fa90: uiOrthoShadowFilter. One definition, two functions: its dynamic initializer 0x142b4fa90 and its atexit
// destructor 0x142c0b7d0.
SettingT<INIPrefSettingCollection> uiOrthoShadowFilter("uiOrthoShadowFilter:Display", 3u);
}   // namespace ns_init_uiOrthoShadowFilter

// @f4 0x142b4faf0  bsshader/shaders/BSDFLightShader.cpp:42
namespace ns_init_uiShadowFilter {
// src: PC_PDB_2019 0x142b4faf0: uiShadowFilter. One definition, two functions: its dynamic initializer 0x142b4faf0 and its atexit
// destructor 0x142c0b810.
SettingT<INIPrefSettingCollection> uiShadowFilter("uiShadowFilter:Display", 3u);
}   // namespace ns_init_uiShadowFilter

// @f4 0x142c0b7d0
// src: PC_PDB_2019 0x142b4fa90: uiOrthoShadowFilter. One definition, two functions: its dynamic initializer 0x142b4fa90 and its atexit
// destructor 0x142c0b7d0.
SettingT<INIPrefSettingCollection> uiOrthoShadowFilter("uiOrthoShadowFilter:Display", 3u);

// @f4 0x142c0b810
namespace ns_atexit_uiShadowFilter {
// src: PC_PDB_2019 0x142b4faf0: uiShadowFilter. One definition, two functions: its dynamic initializer 0x142b4faf0 and its atexit
// destructor 0x142c0b810.
SettingT<INIPrefSettingCollection> uiShadowFilter("uiShadowFilter:Display", 3u);
}   // namespace ns_atexit_uiShadowFilter
