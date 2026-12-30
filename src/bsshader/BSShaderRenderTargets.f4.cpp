// Functions of bsshader/BSShaderRenderTargets in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4edc0  bsshader/BSShaderRenderTargets.cpp:30
namespace ns_init_iShadowMapResolution {
// src: PC_PDB_2019 0x142b4edc0: iShadowMapResolution. One definition, two functions: its dynamic initializer 0x142b4edc0 and its atexit
// destructor 0x142c0b4b0.
SettingT<INIPrefSettingCollection> iShadowMapResolution("iShadowMapResolution:Display", 2048);
}   // namespace ns_init_iShadowMapResolution

// @f4 0x142b4ee20  bsshader/BSShaderRenderTargets.cpp:29
namespace ns_init_uPipboyTargetHeight {
// src: PC_PDB_2019 0x142b4ee20: uPipboyTargetHeight. One definition, two functions: its dynamic initializer 0x142b4ee20 and its atexit
// destructor 0x142c0b4f0.
SettingT<INIPrefSettingCollection> uPipboyTargetHeight("uPipboyTargetHeight:Display", 700u);
}   // namespace ns_init_uPipboyTargetHeight

// @f4 0x142c0b4b0
// src: PC_PDB_2019 0x142b4edc0: iShadowMapResolution. One definition, two functions: its dynamic initializer 0x142b4edc0 and its atexit
// destructor 0x142c0b4b0.
SettingT<INIPrefSettingCollection> iShadowMapResolution("iShadowMapResolution:Display", 2048);

// @f4 0x142c0b4f0
namespace ns_atexit_uPipboyTargetHeight {
// src: PC_PDB_2019 0x142b4ee20: uPipboyTargetHeight. One definition, two functions: its dynamic initializer 0x142b4ee20 and its atexit
// destructor 0x142c0b4f0.
SettingT<INIPrefSettingCollection> uPipboyTargetHeight("uPipboyTargetHeight:Display", 700u);
}   // namespace ns_atexit_uPipboyTargetHeight
