// BGSCharacterTint
// src: PC_PDB_2019
#pragma once

namespace BGSCharacterTint
{
    enum EntrySlot
    {
        Slot_Masks_Start,
        Slot_ForeheadMask = 0,
        Slot_EyesMask,
        Slot_NoseMask,
        Slot_EarsMask,
        Slot_CheeksMask,
        Slot_MouthMask,
        Slot_NeckMask,
        Slot_Palettes_Start,
        Slot_LipColor = 7,
        Slot_CheekColor,
        Slot_Eyeliner,
        Slot_EyeSocketUpper,
        Slot_EyeSocketLower,
        Slot_SkinTone,
        Slot_Paint,
        Slot_Laugh_Lines,
        Slot_Cheek_Color_Lower,
        Slot_Nose,
        Slot_Chin,
        Slot_Neck,
        Slot_Forehead,
        Slot_Dirt,
        Slot_Textures_Start,
        Slot_Scars = 0x15,
        Slot_FaceDetail,
        Slot_Brow,
        Slot_Wrinkles,
        Slot_Beard,
        Slot_Count,
    };

    enum BlendOp
    {
        Op_Default,
        Op_Multiply,
        Op_Overlay,
        Op_Soft_Light,
        Op_Hard_Light,
        Op_Count,
    };
}
