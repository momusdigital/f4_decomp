// ImageSpaceManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/ImageSpaceEffect.h"
#include "shared/NiColorA.h"
#include "shared/NiRect.h"
#include "shared/NiTPrimitiveArray.h"
#include "types/ImageSpaceData.h"
#include "types/ImageSpaceLUTData.h"

class BSFixedString;
class BSTriShape;
struct ImageSpaceBaseData;
class ImageSpaceEffect;
class ImageSpaceEffectParam;
struct ImageSpaceLUTData;
class NiBound;
class NiPoint2;
class NiTexture;

struct ImageSpaceModData;
class NiPoint3;
class ImageSpaceManager
{
public:
    // src: PC_PDB_2019
    enum ImageSpaceEffectEnum
    {
        EFFECT_WORLD_CAMERA,
        EFFECT_TEMPORAL_AA_PRE_HDR,
        EFFECT_SUNBEAMS,
        EFFECT_HDR,
        EFFECT_HDR_CS,
        EFFECT_REFRACTION,
        EFFECT_DEPTH_OF_FIELD,
        EFFECT_DEPTH_OF_FIELD_SPLIT_SCREEN,
        EFFECT_RADIAL_BLUR,
        EFFECT_FULLSCREEN_BLUR,
        EFFECT_MOTIONBLUR,
        EFFECT_GETHIT,
        EFFECT_VATS_TARGET,
        EFFECT_FULLSCREEN_COLOR,
        EFFECT_SHADER_GAMMA_CORRECT,
        EFFECT_SHADER_GAMMA_CORRECT_LUT,
        EFFECT_SHADER_GAMMA_CORRECT_RESIZE,
        EFFECT_SHADER_FXAA,
        EFFECT_TEMPORAL_AA,
        EFFECT_TEMPORAL_OLD_AA,
        EFFECT_BOKEH_DEPTH_OF_FIELD,
        EFFECT_UPSAMPLE_DYNAMIC_RESOLUTION,
        EFFECT_ENDOFFRAME_END,
        EFFECT_MAP = 0x16,
        EFFECT_BLUR_START,
        EFFECT_BLUR3 = 0x17,
        EFFECT_BLUR5,
        EFFECT_BLUR7,
        EFFECT_BLUR9,
        EFFECT_BLUR11,
        EFFECT_BLUR13,
        EFFECT_BLUR15,
        EFFECT_BLUR_END = 0x1d,
        EFFECT_NONHDR_BLUR3,
        EFFECT_NONHDR_BLUR5,
        EFFECT_NONHDR_BLUR7,
        EFFECT_NONHDR_BLUR9,
        EFFECT_NONHDR_BLUR11,
        EFFECT_NONHDR_BLUR13,
        EFFECT_NONHDR_BLUR15,
        EFFECT_BRIGHTPASS_BLUR3,
        EFFECT_BRIGHTPASS_BLUR5,
        EFFECT_BRIGHTPASS_BLUR7,
        EFFECT_BRIGHTPASS_BLUR9,
        EFFECT_BRIGHTPASS_BLUR11,
        EFFECT_BRIGHTPASS_BLUR13,
        EFFECT_BRIGHTPASS_BLUR15,
        EFFECT_BRIGHTPASS_HDR_BLUR15_320x180CS,
        EFFECT_BRIGHTPASS_HDR_BLUR15_480x270CS,
        EFFECT_BRIGHTPASS_HDR_BLUR15_1024x1024CS,
        EFFECT_BLUR_CS_START,
        EFFECT_BLUR3_480x270CS = 0x2f,
        EFFECT_BLUR5_480x270CS,
        EFFECT_BLUR7_480x270CS,
        EFFECT_BLUR9_480x270CS,
        EFFECT_BLUR11_480x270CS,
        EFFECT_BLUR13_480x270CS,
        EFFECT_BLUR15_480x270CS,
        EFFECT_BLUR_CS_END = 0x35,
        EFFECT_BRIGHTPASS_BLUR3_480x270CS,
        EFFECT_BRIGHTPASS_BLUR5_480x270CS,
        EFFECT_BRIGHTPASS_BLUR7_480x270CS,
        EFFECT_BRIGHTPASS_BLUR9_480x270CS,
        EFFECT_BRIGHTPASS_BLUR11_480x270CS,
        EFFECT_BRIGHTPASS_BLUR13_480x270CS,
        EFFECT_BRIGHTPASS_BLUR15_480x270CS,
        EFFECT_WATER_DISPLACEMENT,
        EFFECT_NOISE,
        EFFECT_RAINSPLASH,
        EFFECT_VLS_LIGHT,
        EFFECT_VLS,
        EFFECT_PIPBOY_SCREEN,
        EFFECT_HUD_GLASS,
        EFFECT_MOD_MENU,
        EFFECT_AO,
        EFFECT_SAO,
        EFFECT_SAO_CS,
        EFFECT_TOP_LEVEL_END,
        EFFECT_NIGHTVISION = 0x48,
        EFFECT_END = 0x48,
        EFFECT_SHADER_START = 0x48,
        EFFECT_SHADER_COPY = 0x48,
        EFFECT_SHADER_COPY_SCALE_BIAS,
        EFFECT_SHADER_COPY_VIS_ALPHA,
        EFFECT_SHADER_GREYSCALE,
        EFFECT_SHADER_DOWNSAMPLE_DEPTH,
        EFFECT_SHADER_COPY_STENCIL,
        EFFECT_SHADER_COPY_WATER_MASK,
        EFFECT_SHADER_COPY_SHADOWMAPTOARRAY,
        EFFECT_SHADER_REFRACTION,
        EFFECT_SHADER_DOUBLEVIS,
        EFFECT_SHADER_TEXTUREMASK,
        EFFECT_SHADER_MAP,
        EFFECT_SHADER_WORLD_CAMERA,
        EFFECT_SHADER_WORLD_CAMERA_NO_SKY_BLUR,
        EFFECT_SHADER_DEPTH_OF_FIELD,
        EFFECT_SHADER_DEPTH_OF_FIELD_FOGGED,
        EFFECT_SHADER_DEPTH_OF_FIELD_SPLIT_SCREEN,
        EFFECT_SHADER_BOKEH_DEPTH_OF_FIELD_PASS1,
        EFFECT_SHADER_BOKEH_DEPTH_OF_FIELD_PASS2,
        EFFECT_SHADER_BOKEH_DEPTH_OF_FIELD_PASS3,
        EFFECT_SHADER_BOKEH_DEPTH_OF_FIELD_PASS4,
        EFFECT_SHADER_BOKEH_DEPTH_OF_FIELD_PASS4_FOGGED,
        EFFECT_SHADER_DISTANT_BLUR,
        EFFECT_SHADER_DISTANT_BLUR_FOGGED,
        EFFECT_SHADER_RADIAL_BLUR,
        EFFECT_SHADER_RADIAL_BLUR_MED,
        EFFECT_SHADER_RADIAL_BLUR_HIGH,
        EFFECT_SHADER_HDR_BLENDINSHADER_CINEMATIC,
        EFFECT_SHADER_HDR_BLENDINSHADER_CINEMATIC_FADE,
        EFFECT_SHADER_HDR_DOWNSAMPLE16,
        EFFECT_SHADER_HDR_DOWNSAMPLE4,
        EFFECT_SHADER_HDR_DOWNSAMPLE16LUM,
        EFFECT_SHADER_HDR_DOWNSAMPLE4RGB2LUM,
        EFFECT_SHADER_HDR_DOWNSAMPLE4_LUMCLAMP,
        EFFECT_SHADER_HDR_DOWNSAMPLE4_LIGHTADAPT,
        EFFECT_SHADER_HDR_DOWNSAMPLE16_LUMCLAMP,
        EFFECT_SHADER_HDR_DOWNSAMPLE16_LIGHTADAPT,
        EFFECT_SHADER_HDR_DOWNSAMPLE4CS,
        EFFECT_SHADER_HDR_DOWNSAMPLE64RGB2LUMCS,
        EFFECT_SHADER_HDR_DOWNSAMPLE4LUMCS,
        EFFECT_SHADER_HDR_DOWNSAMPLE16LUMCS,
        EFFECT_SHADER_HDR_DOWNSAMPLE2_LIGHTADAPTCS,
        EFFECT_SHADER_BLUR_START,
        EFFECT_SHADER_BLUR3 = 0x72,
        EFFECT_SHADER_BLUR5,
        EFFECT_SHADER_BLUR7,
        EFFECT_SHADER_BLUR9,
        EFFECT_SHADER_BLUR11,
        EFFECT_SHADER_BLUR13,
        EFFECT_SHADER_BLUR15,
        EFFECT_SHADER_BLUR_END = 0x78,
        EFFECT_SHADER_HDR_BLURX15_320CS,
        EFFECT_SHADER_HDR_BLURX15_480CS,
        EFFECT_SHADER_HDR_BLURX15_1024CS,
        EFFECT_SHADER_NONHDR_BLUR_START,
        EFFECT_SHADER_NONHDR_BLUR3 = 0x7c,
        EFFECT_SHADER_NONHDR_BLUR5,
        EFFECT_SHADER_NONHDR_BLUR7,
        EFFECT_SHADER_NONHDR_BLUR9,
        EFFECT_SHADER_NONHDR_BLUR11,
        EFFECT_SHADER_NONHDR_BLUR13,
        EFFECT_SHADER_NONHDR_BLUR15,
        EFFECT_SHADER_NONHDR_BLUR_END = 0x82,
        EFFECT_SHADER_BRIGHTPASS_BLUR_START,
        EFFECT_SHADER_BRIGHTPASS_BLUR3 = 0x83,
        EFFECT_SHADER_BRIGHTPASS_BLUR5,
        EFFECT_SHADER_BRIGHTPASS_BLUR7,
        EFFECT_SHADER_BRIGHTPASS_BLUR9,
        EFFECT_SHADER_BRIGHTPASS_BLUR11,
        EFFECT_SHADER_BRIGHTPASS_BLUR13,
        EFFECT_SHADER_BRIGHTPASS_BLUR15,
        EFFECT_SHADER_BRIGHTPASS_BLUR_END = 0x89,
        EFFECT_SHADER_BRIGHTPASS_HDR_BLURY15_180CS,
        EFFECT_SHADER_BRIGHTPASS_HDR_BLURY15_270CS,
        EFFECT_SHADER_BRIGHTPASS_HDR_BLURY15_1024CS,
        EFFECT_SHADER_WATER_DISPLACEMENT_START,
        EFFECT_SHADER_WATER_DISPLACEMENT_CLEAR_SIMULATION = 0x8d,
        EFFECT_SHADER_WATER_DISPLACEMENT_TEX_OFFSET,
        EFFECT_SHADER_WATER_DISPLACEMENT_WADING_RIPPLE,
        EFFECT_SHADER_WATER_DISPLACEMENT_RAIN_RIPPLE,
        EFFECT_SHADER_WATER_DISPLACEMENT_WADING_HEIGHTMAP,
        EFFECT_SHADER_WATER_DISPLACEMENT_RAIN_HEIGHTMAP,
        EFFECT_SHADER_WATER_DISPLACEMENT_BLEND_HEIGHTMAPS,
        EFFECT_SHADER_WATER_DISPLACEMENT_SMOOTH_HEIGHTMAP,
        EFFECT_SHADER_WATER_DISPLACEMENT_NORMALS,
        EFFECT_SHADER_WATER_DISPLACEMENT_END = 0x95,
        EFFECT_SHADER_NOISE_SCROLL_AND_BLEND,
        EFFECT_SHADER_NOISE_NORMALMAP,
        EFFECT_SHADER_LOCAL_MAP,
        EFFECT_SHADER_LOCAL_MAP_COMPANION,
        EFFECT_SHADER_ALPHA_BLEND,
        EFFECT_SHADER_PIPBOY_SCREEN,
        EFFECT_SHADER_HUD_GLASS,
        EFFECT_SHADER_HUD_GLASS_DROPSHADOW,
        EFFECT_SHADER_HUD_GLASS_BLURY,
        EFFECT_SHADER_HUD_GLASS_BLURX,
        EFFECT_SHADER_HUD_GLASS_MARKERS,
        EFFECT_SHADER_VATS_TARGET_DEBUG,
        EFFECT_SHADER_VATS_TARGET,
        EFFECT_SHADER_MOD_MENU_EFFECT,
        EFFECT_SHADER_MOD_MENU_GLOW_COMPOSITE,
        EFFECT_SHADER_AO,
        EFFECT_SHADER_AO_BLUR,
        EFFECT_SHADER_VLS_SPOTLIGHT,
        EFFECT_SHADER_VLS_APPLICATION,
        EFFECT_SHADER_VLS_COMPOSITE,
        EFFECT_SHADER_VLS_SLICE_COORD,
        EFFECT_SHADER_VLS_SLICE_INTERP,
        EFFECT_SHADER_VLS_SLICE_STENCIL,
        EFFECT_SHADER_VLS_SLICE_SCATTER_RAY,
        EFFECT_SHADER_VLS_SLICE_SCATTER_INTERP,
        EFFECT_SHADER_VLS_SCATTER_ACCUM,
        EFFECT_SHADER_SAO_CAMERAZ,
        EFFECT_SHADER_SAO_MINIFY,
        EFFECT_SHADER_SAO_RAWAO,
        EFFECT_SHADER_SAO_BLUR_H,
        EFFECT_SHADER_SAO_BLUR_V,
        EFFECT_SHADER_SAO_RAWAO_EDITOR,
        EFFECT_SHADER_SAO_CAMERAZ_CS,
        EFFECT_SHADER_SAO_MINIFY_CS,
        EFFECT_SHADER_SAO_CAMERAZ_AND_MIPS_CS,
        EFFECT_SHADER_SAO_MIPS_CS,
        EFFECT_SHADER_SAO_RAWAO_CS,
        EFFECT_SHADER_SAO_BLUR_H_CS,
        EFFECT_SHADER_SAO_BLUR_V_CS,
        EFFECT_SHADER_MOTIONBLUR,
        EFFECT_SHADER_TEMPORAL_AA,
        EFFECT_SHADER_TEMPORAL_AA_MASKED,
        EFFECT_SHADER_TEMPORAL_AA_POWERARMOR,
        EFFECT_SHADER_GAMMA_LINEARIZE,
        EFFECT_SHADER_SUNBEAMS,
        EFFECT_SHADER_SSR_PREPASS,
        EFFECT_SHADER_SSR_RAYTRACING,
        EFFECT_SHADER_SSR_BLURH,
        EFFECT_SHADER_SSR_BLURV,
        EFFECT_SHADER_LENSFLARE,
        EFFECT_SHADER_RAINSPLASH_SPAWN,
        EFFECT_SHADER_RAINSPLASH_UPDATE,
        EFFECT_SHADER_RAINSPLASH_DRAW,
        EFFECT_SHADER_LENSFLAREVISIBILITY,
        EFFECT_SHADER_UPSAMPLE_DYNAMIC_RESOLUTION,
        EFFECT_SHADER_FULLSCREEN_COLOR,
        EFFECT_SHADER_HUDGLASS_CLEAR,
        EFFECT_SHADER_HUDGLASS_COPY,
        EFFECT_SHADER_CS_V_START,
        EFFECT_SHADER_ISBlur3_V_270_CS = 0xd0,
        EFFECT_SHADER_ISBlur5_V_270_CS,
        EFFECT_SHADER_ISBlur7_V_270_CS,
        EFFECT_SHADER_ISBlur9_V_270_CS,
        EFFECT_SHADER_ISBlur11_V_270_CS,
        EFFECT_SHADER_ISBlur13_V_270_CS,
        EFFECT_SHADER_ISBlur15_V_270_CS,
        EFFECT_SHADER_CS_V_END,
        EFFECT_SHADER_CS_H_START,
        EFFECT_SHADER_ISBlur3_H_480_CS = 0xd8,
        EFFECT_SHADER_ISBlur5_H_480_CS,
        EFFECT_SHADER_ISBlur7_H_480_CS,
        EFFECT_SHADER_ISBlur9_H_480_CS,
        EFFECT_SHADER_ISBlur11_H_480_CS,
        EFFECT_SHADER_ISBlur13_H_480_CS,
        EFFECT_SHADER_ISBlur15_H_480_CS,
        EFFECT_SHADER_CS_H_END,
        EFFECT_SHADER_BRIGHTPASS_CS_V_START,
        EFFECT_SHADER_ISBrightPassBlur3_V_270_CS = 0xe0,
        EFFECT_SHADER_ISBrightPassBlur5_V_270_CS,
        EFFECT_SHADER_ISBrightPassBlur7_V_270_CS,
        EFFECT_SHADER_ISBrightPassBlur9_V_270_CS,
        EFFECT_SHADER_ISBrightPassBlur11_V_270_CS,
        EFFECT_SHADER_ISBrightPassBlur13_V_270_CS,
        EFFECT_SHADER_ISBrightPassBlur15_V_270_CS,
        EFFECT_SHADER_BRIGHTPASS_CS_V_END,
        EFFECT_COUNT,
        EFFECT_NONE = -1,
    };

    void Initialize();
    ImageSpaceEffect *GetEffect(int) const;
    void RenderEffectRange(int, int, int, int);
    void RenderEffect(ImageSpaceEffect *, NiTexture *, int, ImageSpaceEffectParam *);
    void RenderEffect(int, NiTexture *, NiTexture *, int, ImageSpaceEffectParam *);
    void RenderEffect(int, NiTexture *, int, ImageSpaceEffectParam *);
    void RenderEffect(ImageSpaceEffect *, int, int, int, ImageSpaceEffectParam *);
    void RenderEffect(ImageSpaceEffect *, int, int, ImageSpaceEffectParam *);
    void RenderEffect(int, int, ImageSpaceEffectParam *);
    void RenderEffect(int, int, int, ImageSpaceEffectParam *);
    static void Copy(int, int);
    static void Gamma(int, int, bool);
    void UpdateDynamicGeometry();
    void SetBaseData(const ImageSpaceBaseData *);
    void SetOverrideBaseData(const ImageSpaceBaseData *);
    ImageSpaceBaseData *GetConsoleBaseData();
    void ResetToBaseData();
    void SetLUTData(const ImageSpaceLUTData *);
    static void GetRadialBlurCenterFromWorldBound(const NiBound &, NiPoint2 &);
    BSTriShape *CreatePartialScreenGeometry(unsigned int, unsigned int);
    BSTriShape *CreatePartialScreenGeometry(float, float);
    static int GetOrCreateLUTDataTexture(NiPointer<NiTexture> &, const BSFixedString &);
    void InitGeometry();
    void ShutdownEffects();
    static void UpdateLUTData(ImageSpaceLUTData &, const ImageSpaceLUTData &);

    NiRect<int> ScissorRect;   // 0x0
    NiTPrimitiveArray<ImageSpaceEffect *> pEffectList;   // 0x10
    NiPointer<BSTriShape> spScreenTriShape;   // 0x28
    NiPointer<BSTriShape> spScreenTriShapeColors;   // 0x30
    NiPointer<BSTriShape> spDynamicScreenTriShape;   // 0x38
    NiPointer<BSTriShape> spPartialScreenTriShape;   // 0x40
    bool bEnablePartialRender;   // 0x48
    int iMainTarget;   // 0x4c
    NiColorA kRefractionTint;   // 0x50
    const ImageSpaceBaseData *pBaseData;   // 0x60
    const ImageSpaceBaseData *pOverRideBaseData;   // 0x68
    const ImageSpaceBaseData *pUnderwaterBaseData;   // 0x70
    ImageSpaceBaseData *pConsoleBaseData;   // 0x78
    ImageSpaceData kCurrentEOFData;   // 0x80
    ImageSpaceLUTData LUTData;   // 0x130
    ImageSpaceLUTData *pOverrideLUTData;   // 0x1a0
    float MotionBlurIntensity;   // 0x1a8
    float MotionBlurMaxBlur;   // 0x1ac
    unsigned int ForceNoBokehDepthOfField;   // 0x1b0
    bool bIsReady;   // 0x1b4
    bool bSaveTarget;   // 0x1b5
    bool UseBokehDepthOfField;   // 0x1b6

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Shutdown();
    void AddEffect(int, ImageSpaceEffect *);
    bool IsEffectActive(int) const;
    void SetupEffects();
    void ReloadShaders();
    void RenderEndOfFrameEffects(int, int);
    void SetUnderwaterBaseData(const ImageSpaceBaseData *);
    void PushEOFData();
    void RestoreEOFData();
    void ApplyModifier(const ImageSpaceBaseData &, const ImageSpaceBaseData &, const ImageSpaceModData &, float);
    void ApplyModData(const ImageSpaceModData &);
    void ApplyModDataLimited(const ImageSpaceModData &);
    void FinishApplyModifiers();
    const ImageSpaceLUTData *GetLUTData() const;
    void SetOverrideLUTData(const ImageSpaceLUTData *);
    static void GetDepthOfFieldParamsFromPoint(const NiPoint3 &, NiPoint2 &);
    static void GetDepthOfFieldParamsFromWorldBound(const NiBound &, NiPoint2 &);
    const ImageSpaceBaseData &QInitBaseData();
    BSTriShape *QScreenTriShape() const;
    BSTriShape *QPartialScreenTriShape() const;
    void InitEffects();
    void ShutdownGeometry();
    void PrepareEndOfFrameEffects();
    void PrepareEffectRange(int, int);
};   // 0x1b8
