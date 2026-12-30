// Scaleform::GFx
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
namespace GFx
{
    enum FocusMovedType
    {
        GFx_FocusMovedByMouse = 1,
        GFx_FocusMovedByKeyboard,
        GFx_FocusMovedByAS,
    };

    enum TagType
    {
        Tag_End,
        Tag_EndFrame,
        Tag_DefineShape,
        Tag_PlaceObject = 4,
        Tag_RemoveObject,
        Tag_DefineBitsJpeg,
        Tag_ButtonCharacter,
        Tag_JpegTables,
        Tag_SetBackgroundColor,
        Tag_DefineFont,
        Tag_DefineText,
        Tag_DoAction,
        Tag_DefineFontInfo,
        Tag_DefineSound,
        Tag_StartSound,
        Tag_ButtonSound = 0x11,
        Tag_SoundStreamHead,
        Tag_SoundStreamBlock,
        Tag_DefineBitsLossless,
        Tag_DefineBitsJpeg2,
        Tag_DefineShape2,
        Tag_Protect = 0x18,
        Tag_PlaceObject2 = 0x1a,
        Tag_RemoveObject2 = 0x1c,
        Tag_DefineShape3 = 0x20,
        Tag_DefineText2,
        Tag_DefineEditText = 0x25,
        Tag_ButtonCharacter2 = 0x22,
        Tag_DefineBitsJpeg3,
        Tag_DefineBitsLossless2,
        Tag_Sprite = 0x27,
        Tag_FrameLabel = 0x2b,
        Tag_SoundStreamHead2 = 0x2d,
        Tag_DefineShapeMorph,
        Tag_DefineFont2 = 0x30,
        Tag_Export = 0x38,
        Tag_Import,
        Tag_DoInitAction = 0x3b,
        Tag_DefineVideoStream,
        Tag_DefineFontInfo2 = 0x3e,
        Tag_DebugID,
        Tag_SetTabIndex = 0x42,
        Tag_FileAttributes = 0x45,
        Tag_PlaceObject3,
        Tag_Import2,
        Tag_CSMTextSettings = 0x4a,
        Tag_DefineFont3,
        Tag_SymbolClass,
        Tag_Metadata,
        Tag_DefineScale9Grid,
        Tag_DoAbc = 0x52,
        Tag_DefineShape4,
        Tag_DefineShapeMorph2,
        Tag_DefineSceneAndFrameLabelData = 0x56,
        Tag_DefineBinaryData,
        Tag_DefineFontName,
        Tag_StartSound2,
        Tag_DefineBitsJpeg4,
        Tag_DefineFont4,
        Tag_SWF_TagTableEnd,
        Tag_ExporterInfo = 0x3e8,
        Tag_FontTextureInfo = 0x3ea,
        Tag_DefineExternalGradient,
        Tag_DefineGradientMap,
        Tag_DefineCompactedFont,
        Tag_DefineExternalSound,
        Tag_DefineExternalStreamSound,
        Tag_DefineSubImage,
        Tag_DefineExternalImage,
        Tag_GFX_TagTableEnd,
        Tag_GFX_TagTableBegin = 0x3e8,
    };

    enum PlayState
    {
        State_Playing,
        State_Stopped,
    };
}
}
