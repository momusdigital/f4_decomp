// BGSBodyPartDefs
// src: PC_PDB_2019
#pragma once

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = -1,
        LIMB_BEGIN,
        LIMB_TORSO = 0,
        LIMB_HEAD_1,
        LIMB_EYE_1,
        LIMB_LOOKAT_1,
        LIMB_FLY_GRAB,
        LIMB_HEAD_2,
        LIMB_LEFT_ARM_1,
        LIMB_LEFT_ARM_2,
        LIMB_RIGHT_ARM_1,
        LIMB_RIGHT_ARM_2,
        LIMB_LEFT_LEG_1,
        LIMB_LEFT_LEG_2,
        LIMB_LEFT_LEG_3,
        LIMB_RIGHT_LEG_1,
        LIMB_RIGHT_LEG_2,
        LIMB_RIGHT_LEG_3,
        LIMB_BRAIN,
        LIMB_WEAPON,
        LIMB_ROOT,
        LIMB_COM,
        LIMB_PELVIS,
        LIMB_CAMERA,
        LIMB_OFFSET_ROOT,
        LIMB_LEFT_FOOT,
        LIMB_RIGHT_FOOT,
        LIMB_FACE_TARGET_SOURCE,
        LIMB_COUNT,
    };

    enum CAUSE_OF_DEATH
    {
        CAUSE_OF_DEATH_NONE = -1,
        CAUSE_OF_DEATH_EXPLOSION,
        CAUSE_OF_DEATH_GUN,
        CAUSE_OF_DEATH_BLUNT_WEAPON,
        CAUSE_OF_DEATH_HAND_TO_HAND,
        CAUSE_OF_DEATH_OBJECT_IMPACT,
        CAUSE_OF_DEATH_POISON,
        CAUSE_OF_DEATH_DECAPITATION,
        CAUSE_OF_DEATH_COUNT,
    };
}
