// Scaleform::Render
// src: PC_PDB_2019
#pragma once

namespace Scaleform
{
namespace Render
{
    enum StateType
    {
        State_None,
        State_BlendMode,
        State_Scale9,
        State_Filter,
        State_MaskNode,
        State_ViewMatrix3D,
        State_ProjectionMatrix3D,
        State_UserData,
        State_OrigScale9Parent,
        State_Internal_MaskOwner,
        State_OrigNodeBounds,
        State_Type_Count,
    };

    enum PathEdgeType
    {
        Edge_LineTo = 1,
        Edge_QuadTo,
        Edge_CubicTo,
        Edge_EndPath = 0,
        Edge_MaxCoord = 6,
    };

    enum HALNotifyType
    {
        HAL_Initialize,
        HAL_Shutdown,
        HAL_PrepareForReset,
        HAL_RestoreAfterReset,
        HAL_FinalPassBegin,
    };

    enum ProfilerModes
    {
        Profile_None,
        Profile_Overdraw,
        Profile_Batch,
        Profile_Blending,
        Profile_TextureDensity,
        Profile_Count,
        Profile_All = -1,
    };

    enum ProfilerUniform
    {
        ProfileUniform_TextureSize,
        ProfileUniform_TextureMips,
    };

    enum SortKeyType
    {
        SortKey_None,
        SortKey_PrimitiveFill,
        SortKey_MeshProvider,
        SortKey_Text,
        SortKey_MaskStart,
        SortKey_MaskEnd,
        SortKey_BlendModeStart,
        SortKey_BlendModeEnd,
        SortKey_FilterStart,
        SortKey_FilterEnd,
        SortKey_ViewMatrix3DStart,
        SortKey_ViewMatrix3DEnd,
        SortKey_ProjectionMatrix3DStart,
        SortKey_ProjectionMatrix3DEnd,
        SortKey_UserDataStart,
        SortKey_UserDataEnd,
    };

    enum BlendMode
    {
        Blend_None,
        Blend_Normal,
        Blend_Layer,
        Blend_Multiply,
        Blend_Screen,
        Blend_Lighten,
        Blend_Darken,
        Blend_Difference,
        Blend_Add,
        Blend_Subtract,
        Blend_Invert,
        Blend_Alpha,
        Blend_Erase,
        Blend_Overlay,
        Blend_HardLight,
        Blend_Overwrite,
        Blend_OverwriteAll,
        Blend_FullAdditive,
        Blend_FilterBlend,
        Blend_Ignore,
        Blend_Count,
        Blend_Invalid,
    };

    enum FilterType
    {
        Filter_Blur,
        Filter_Shadow,
        Filter_Glow,
        Filter_Bevel,
        Filter_GradientGlow,
        Filter_GradientBevel,
        Filter_Blur_End = 5,
        Filter_ColorMatrix = 8,
        Filter_Convolution,
        Filter_DisplacementMap,
        Filter_CacheAsBitmap,
    };

    enum TextLayerType
    {
        TextLayer_Background,
        TextLayer_Selection,
        TextLayer_Shadow,
        TextLayer_ShadowText,
        TextLayer_RasterText,
        TextLayer_PackedText,
        TextLayer_PackedDFAText,
        TextLayer_Images,
        TextLayer_Shapes,
        TextLayer_Underline,
        TextLayer_Cursor,
        TextLayer_Mask,
        TextLayer_Shapes_Masked,
        TextLayer_Underline_Masked,
    };

    enum FenceType
    {
        FenceType_Vertex,
        FenceType_Fragment,
    };

    enum MeshUseStatus
    {
        MUS_Uncached,
        MUS_LRUTail,
        MUS_PrevFrame,
        MUS_ThisFrame,
        MUS_InUse,
        MUS_Pinned,
    };

    enum PrimitiveFillType
    {
        PrimFill_None,
        PrimFill_Mask,
        PrimFill_SolidColor,
        PrimFill_VColor,
        PrimFill_VColor_EAlpha,
        PrimFill_Texture,
        PrimFill_Texture_EAlpha,
        PrimFill_Texture_VColor,
        PrimFill_Texture_VColor_EAlpha,
        PrimFill_2Texture,
        PrimFill_2Texture_EAlpha,
        PrimFill_UVTexture,
        PrimFill_UVTextureAlpha_VColor,
        PrimFill_UVTextureDFAlpha_VColor,
        PrimFill_Type_Count,
    };

    enum FillType
    {
        Fill_None,
        Fill_Mask,
        Fill_SolidColor,
        Fill_VColor,
        Fill_Image,
        Fill_Gradient,
        Fill_VColor_TestKey,
    };

    enum VertexElementType
    {
        VET_Argument_Flag = 0x10000,
        VET_Type_Mask = 0xffff,
        VET_Components_Mask = 0xf,
        VET_CompType_Mask = 0xf0,
        VET_CompType_Shift = 4,
        VET_Usage_Mask = 0xf00,
        VET_Usage_Shift = 8,
        VET_Index_Mask = 0xf000,
        VET_Index_Shift = 0xc,
        VET_U8N = 0x10,
        VET_U8 = 0x20,
        VET_S16 = 0x30,
        VET_U16 = 0x40,
        VET_U32 = 0x50,
        VET_F32 = 0x60,
        VET_I8 = 0x70,
        VET_I16 = 0x80,
        VET_None = 0,
        VET_Pos = 0x100,
        VET_Color = 0x200,
        VET_TexCoord = 0x300,
        VET_Instance = 0x400,
        VET_Index1 = 0x1000,
        VET_Index2 = 0x2000,
        VET_XY16i = 0x132,
        VET_XYZ16i,
        VET_XY32f = 0x162,
        VET_XYZ32f,
        VET_UV32f = 0x362,
        VET_ColorRGBA8 = 0x214,
        VET_ColorARGB8 = 0x251,
        VET_FactorAlpha8 = 0x1211,
        VET_T0Weight8 = 0x2211,
        VET_IndexedFactors = 0x1272,
        VET_Instance8 = 0x10421,
    };

    enum ResizeImageType
    {
        ResizeNone,
        ResizeRgbToRgb,
        ResizeRgbaToRgba,
        ResizeRgbToRgba,
        ResizeGray,
    };

    enum SortKeyTextType
    {
        SortKeyText,
    };
}
}
