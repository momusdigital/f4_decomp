// BGSCharacterMorph
// src: PC_PDB_2019
#pragma once

namespace BGSCharacterMorph
{
    enum Axis
    {
        Axis_PosX,
        Axis_PosY,
        Axis_PosZ,
        Axis_RotX,
        Axis_RotY,
        Axis_RotZ,
        Axis_ScaleX,
        Axis_ScaleY,
        Axis_ScaleZ,
        Axis_Count,
    };

    enum BODY_MORPH_REGION
    {
        BMR_HEAD,
        BMR_UPPER_TORSO,
        BMR_ARMS,
        BMR_LOWER_TORSO,
        BMR_LEGS,
        BMR_COUNT,
    };
}
