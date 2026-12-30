// hkbRagdollModifierUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbGeneratorOutput;
class hkbKeyframeBonesModifier;
class hkbPoweredRagdollControlsModifier;
class hkbRigidBodyRagdollControlsModifier;

class hkbRagdollModifierUtils
{
public:
    static void poweredRagdollControlsModifierModify(const hkbPoweredRagdollControlsModifier &, hkbGeneratorOutput &);
    static void rigidBodyRagdollControlsModifierModify(const hkbRigidBodyRagdollControlsModifier &, hkbGeneratorOutput &);
    static void keyframeBonesModifierModify(const hkbKeyframeBonesModifier &, hkbGeneratorOutput &);
    static void setRealTrackData(hkbGeneratorOutput &, int, float);
};   // 0x1
