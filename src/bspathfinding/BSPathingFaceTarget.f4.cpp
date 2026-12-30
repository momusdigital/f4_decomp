// Functions of bspathfinding/BSPathingFaceTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3c310  bspathfinding/BSPathingFaceTarget.cpp:23
namespace ns_init_fPathingFaceTargetLenToSourcePadScaleSC {
// src: PC_PDB_2019 0x142b3c310: fPathingFaceTargetLenToSourcePadScaleSC. One definition, two functions: its dynamic initializer 0x142b3c310 and its atexit
// destructor 0x142c03120.
SettingT<INISettingCollection> fPathingFaceTargetLenToSourcePadScaleSC("fPathingFaceTargetLenToSourcePadScale:Pathfinding", 1.25f);
}   // namespace ns_init_fPathingFaceTargetLenToSourcePadScaleSC

// @f4 0x142c03120
// src: PC_PDB_2019 0x142b3c310: fPathingFaceTargetLenToSourcePadScaleSC. One definition, two functions: its dynamic initializer 0x142b3c310 and its atexit
// destructor 0x142c03120.
SettingT<INISettingCollection> fPathingFaceTargetLenToSourcePadScaleSC("fPathingFaceTargetLenToSourcePadScale:Pathfinding", 1.25f);
