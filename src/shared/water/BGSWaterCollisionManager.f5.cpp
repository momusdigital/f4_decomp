// Functions of shared/water/BGSWaterCollisionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a682f0  shared/water/BGSWaterCollisionManager.cpp:94
// src: PC_PDB_2019 0x142a682f0: fFloatingObjectBobbingForceMultiplier. One definition, two functions: its dynamic initializer 0x142a682f0 and its atexit
// destructor 0x142bbf5b0.
SettingT<INISettingCollection> fFloatingObjectBobbingForceMultiplier("fFloatingObjectBobbingForceMultiplier:Havok", 0.1f);

// @f4 0x142a68360  shared/water/BGSWaterCollisionManager.cpp:92
// src: PC_PDB_2019 0x142a68360: fFloatingObjectClampOffsetForceDistanceFromCenter. One definition, two functions: its dynamic initializer 0x142a68360 and its atexit
// destructor 0x142bbf5f0.
SettingT<INISettingCollection> fFloatingObjectClampOffsetForceDistanceFromCenter("fFloatingObjectClampOffsetForceDistanceFromCenter:Havok", 0.1f);

// @f4 0x142a683d0  shared/water/BGSWaterCollisionManager.cpp:91
// src: PC_PDB_2019 0x142a683d0: fFloatingObjectFlattenedPrecisionMod. One definition, two functions: its dynamic initializer 0x142a683d0 and its atexit
// destructor 0x142bbf630.
SettingT<INISettingCollection> fFloatingObjectFlattenedPrecisionMod("fFloatingObjectFlattenedPrecisionMod:Havok", 0.01f);

// @f4 0x142a68440  shared/water/BGSWaterCollisionManager.cpp:93
// src: PC_PDB_2019 0x142a68440: fFloatingObjectStartBobAtSubmergedPercent. One definition, two functions: its dynamic initializer 0x142a68440 and its atexit
// destructor 0x142bbf670.
SettingT<INISettingCollection> fFloatingObjectStartBobAtSubmergedPercent("fFloatingObjectStartBobAtSubmergedPercent:Havok", 0.25f);

// @f4 0x142a68510  shared/water/BGSWaterCollisionManager.cpp:95
// src: PC_PDB_2019 0x142a68510: fWaterGravityFactor. One definition, two functions: its dynamic initializer 0x142a68510 and its atexit
// destructor 0x142bbf6b0.
SettingT<INISettingCollection> fWaterGravityFactor("fWaterGravityFactor:Havok", 0.1f);
