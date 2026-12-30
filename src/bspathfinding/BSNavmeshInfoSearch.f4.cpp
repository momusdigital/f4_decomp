// Functions of bspathfinding/BSNavmeshInfoSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x142b3a6f0  bspathfinding/BSNavmeshInfoSearch.cpp:33
namespace ns_init_bWarnIfHighLevelSearchFailsS {
// src: PC_PDB_2019 0x142b3a6f0: bWarnIfHighLevelSearchFailsS. One definition, two functions: its dynamic initializer 0x142b3a6f0 and its atexit
// destructor 0x142c026c0.
SettingT<INISettingCollection> bWarnIfHighLevelSearchFailsS("bWarnIfHighLevelSearchFails:Pathfinding", false);
}   // namespace ns_init_bWarnIfHighLevelSearchFailsS

// @f4 0x142c026c0
// src: PC_PDB_2019 0x142b3a6f0: bWarnIfHighLevelSearchFailsS. One definition, two functions: its dynamic initializer 0x142b3a6f0 and its atexit
// destructor 0x142c026c0.
SettingT<INISettingCollection> bWarnIfHighLevelSearchFailsS("bWarnIfHighLevelSearchFails:Pathfinding", false);

// @f4 0x142c02700
// src: PC_PDB_2019 0x142b3a770: fMinimalUsePathingCostSC. One definition, two functions: its dynamic initializer 0x142b3a770 and its atexit
// destructor 0x142c02700.
SettingT<INISettingCollection> fMinimalUsePathingCostSC("fMinimalUsePathingCost:Pathfinding", 409600.0f);
