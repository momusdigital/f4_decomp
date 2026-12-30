// Functions of bspathfinding/BSNavmeshSearchFilters in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c02ab0
// src: PC_PDB_2019 0x142b3b450: fAvoidPreferredTriangleCrossingMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b450 and its atexit
// destructor 0x142c02ab0.
SettingT<INISettingCollection> fAvoidPreferredTriangleCrossingMultiplierSC("fAvoidPreferredTriangleCrossingMultiplier:Pathfinding", 10.0f);

// @f4 0x142c02af0
// src: PC_PDB_2019 0x142b3b4c0: fAvoidPreferredTriangleMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b4c0 and its atexit
// destructor 0x142c02af0.
SettingT<INISettingCollection> fAvoidPreferredTriangleMultiplierSC("fAvoidPreferredTriangleMultiplier:Pathfinding", 3.0f);

// @f4 0x142c02b30
// src: PC_PDB_2019 0x142b3b530: fBadTriangleMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b530 and its atexit
// destructor 0x142c02b30.
SettingT<INISettingCollection> fBadTriangleMultiplierSC("fBadTriangleMultiplier:Pathfinding", 100.0f);

// @f4 0x142c02b70
// src: PC_PDB_2019 0x142b3b5a0: fMaxEdgeLengthSC. One definition, two functions: its dynamic initializer 0x142b3b5a0 and its atexit
// destructor 0x142c02b70.
SettingT<INISettingCollection> fMaxEdgeLengthSC("fMaxEdgeLength:Pathfinding", 512.0f);

// @f4 0x142c02bb0
// src: PC_PDB_2019 0x142b3b610: fPathingLargeActorRadius. One definition, two functions: its dynamic initializer 0x142b3b610 and its atexit
// destructor 0x142c02bb0.
SettingT<INISettingCollection> fPathingLargeActorRadius("fPathingLargeActorRadius:Pathfinding", 80.0f);

// @f4 0x142c02bf0
// src: PC_PDB_2019 0x142b3b680: fPreferredTriangleMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b680 and its atexit
// destructor 0x142c02bf0.
SettingT<INISettingCollection> fPreferredTriangleMultiplierSC("fPreferredTriangleMultiplier:Pathfinding", 0.01f);

// @f4 0x142c02c30
// src: PC_PDB_2019 0x142b3b6f0: fWaterTriangleCostMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b6f0 and its atexit
// destructor 0x142c02c30.
SettingT<INISettingCollection> fWaterTriangleCostMultiplierSC("fWaterTriangleCostMultiplier:Pathfinding", 4.0f);

// @f4 0x142c02c70
// src: PC_PDB_2019 0x142b3b760: fWaterTriangleCrossingCostMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b760 and its atexit
// destructor 0x142c02c70.
SettingT<INISettingCollection> fWaterTriangleCrossingCostMultiplierSC("fWaterTriangleCrossingCostMultiplier:Pathfinding", 5.0f);
