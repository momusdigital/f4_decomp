// Functions of game/misc/MemoryLevelManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa3450  game/misc/MemoryLevelManager.cpp:53
namespace ns_init_bShowCheckMemoryOutput {
// src: PC_PDB_2019 0x142aa3450: bShowCheckMemoryOutput. One definition, two functions: its dynamic initializer 0x142aa3450 and its atexit
// destructor 0x142bdc230.
SettingT<INISettingCollection> bShowCheckMemoryOutput("bShowCheckMemoryOutput:General", false);
}   // namespace ns_init_bShowCheckMemoryOutput

// @f4 0x142aa34d0  game/misc/MemoryLevelManager.cpp:57
namespace ns_init_uiMemoryLevelBufferSize {
// src: PC_PDB_2019 0x142aa34d0: uiMemoryLevelBufferSize. One definition, two functions: its dynamic initializer 0x142aa34d0 and its atexit
// destructor 0x142bdc270.
SettingT<INISettingCollection> uiMemoryLevelBufferSize("uiMemoryLevelBufferSize:General", 10485760u);
}   // namespace ns_init_uiMemoryLevelBufferSize

// @f4 0x142aa3530  game/misc/MemoryLevelManager.cpp:55
namespace ns_init_uiMemoryLevelIdle {
// src: PC_PDB_2019 0x142aa3530: uiMemoryLevelIdle. One definition, two functions: its dynamic initializer 0x142aa3530 and its atexit
// destructor 0x142bdc2b0.
SettingT<INISettingCollection> uiMemoryLevelIdle("uiMemoryLevelIdle:General", 104857600u);
}   // namespace ns_init_uiMemoryLevelIdle

// @f4 0x142aa3590  game/misc/MemoryLevelManager.cpp:56
namespace ns_init_uiMemoryLevelIdleCritical {
// src: PC_PDB_2019 0x142aa3590: uiMemoryLevelIdleCritical. One definition, two functions: its dynamic initializer 0x142aa3590 and its atexit
// destructor 0x142bdc2f0.
SettingT<INISettingCollection> uiMemoryLevelIdleCritical("uiMemoryLevelIdleCritical:General", 26214400u);
}   // namespace ns_init_uiMemoryLevelIdleCritical

// @f4 0x142aa35f0  game/misc/MemoryLevelManager.cpp:54
// src: PC_PDB_2019 0x142aa35f0: uiMemoryLevelLoading. One definition, two functions: its dynamic initializer 0x142aa35f0 and its atexit
// destructor 0x142bdc330.
SettingT<INISettingCollection> uiMemoryLevelLoading("uiMemoryLevelLoading:General", 419430400u);

// @f4 0x142aa3650  game/misc/MemoryLevelManager.cpp:58
namespace ns_init_uiMemoryLevelNumPasses {
// src: PC_PDB_2019 0x142aa3650: uiMemoryLevelNumPasses. One definition, two functions: its dynamic initializer 0x142aa3650 and its atexit
// destructor 0x142bdc370.
SettingT<INISettingCollection> uiMemoryLevelNumPasses("uiMemoryLevelNumPasses:General", 3u);
}   // namespace ns_init_uiMemoryLevelNumPasses

// @f4 0x142bdc230
namespace ns_atexit_bShowCheckMemoryOutput {
// src: PC_PDB_2019 0x142aa3450: bShowCheckMemoryOutput. One definition, two functions: its dynamic initializer 0x142aa3450 and its atexit
// destructor 0x142bdc230.
SettingT<INISettingCollection> bShowCheckMemoryOutput("bShowCheckMemoryOutput:General", false);
}   // namespace ns_atexit_bShowCheckMemoryOutput

// @f4 0x142bdc270
namespace ns_atexit_uiMemoryLevelBufferSize {
// src: PC_PDB_2019 0x142aa34d0: uiMemoryLevelBufferSize. One definition, two functions: its dynamic initializer 0x142aa34d0 and its atexit
// destructor 0x142bdc270.
SettingT<INISettingCollection> uiMemoryLevelBufferSize("uiMemoryLevelBufferSize:General", 10485760u);
}   // namespace ns_atexit_uiMemoryLevelBufferSize

// @f4 0x142bdc2b0
// src: PC_PDB_2019 0x142aa3530: uiMemoryLevelIdle. One definition, two functions: its dynamic initializer 0x142aa3530 and its atexit
// destructor 0x142bdc2b0.
SettingT<INISettingCollection> uiMemoryLevelIdle("uiMemoryLevelIdle:General", 104857600u);

// @f4 0x142bdc2f0
namespace ns_atexit_uiMemoryLevelIdleCritical {
// src: PC_PDB_2019 0x142aa3590: uiMemoryLevelIdleCritical. One definition, two functions: its dynamic initializer 0x142aa3590 and its atexit
// destructor 0x142bdc2f0.
SettingT<INISettingCollection> uiMemoryLevelIdleCritical("uiMemoryLevelIdleCritical:General", 26214400u);
}   // namespace ns_atexit_uiMemoryLevelIdleCritical

// @f4 0x142bdc330
namespace ns_atexit_uiMemoryLevelLoading {
// src: PC_PDB_2019 0x142aa35f0: uiMemoryLevelLoading. One definition, two functions: its dynamic initializer 0x142aa35f0 and its atexit
// destructor 0x142bdc330.
SettingT<INISettingCollection> uiMemoryLevelLoading("uiMemoryLevelLoading:General", 419430400u);
}   // namespace ns_atexit_uiMemoryLevelLoading

// @f4 0x142bdc370
namespace ns_atexit_uiMemoryLevelNumPasses {
// src: PC_PDB_2019 0x142aa3650: uiMemoryLevelNumPasses. One definition, two functions: its dynamic initializer 0x142aa3650 and its atexit
// destructor 0x142bdc370.
SettingT<INISettingCollection> uiMemoryLevelNumPasses("uiMemoryLevelNumPasses:General", 3u);
}   // namespace ns_atexit_uiMemoryLevelNumPasses
