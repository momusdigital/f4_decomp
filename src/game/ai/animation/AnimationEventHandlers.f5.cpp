// Functions of game/ai/animation/AnimationEventHandlers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab3570  game/ai/animation/AnimationEventHandlers.cpp:138
// src: PC_PDB_2019 0x142ab3570: fKnockdownTargetMagnitude. One definition, two functions: its dynamic initializer 0x142ab3570 and its atexit
// destructor 0x142be7480.
SettingT<INISettingCollection> fKnockdownTargetMagnitude("fKnockdownTargetMagnitude:Gameplay", 100.0f);
