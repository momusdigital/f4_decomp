// BSShaderProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSNonReentrantSpinLock.h"
#include "types/NiShadeProperty.h"

class BSEffectShaderData;
class BSFadeNode;
class BSFixedString;
class BSGeometry;
class BSRenderPass;
class BSShaderAccumulator;
class BSShaderMaterial;
class BSShaderPropertyLightData;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiPoint2;
class NiRTTI;
class NiStream;
class NiTexture;

class BSShaderProperty : public NiShadeProperty
{
public:
    // src: PC_PDB_2019
    enum TextureTypeEnum
    {
        TEXTYPE_DIFFUSE,
        TEXTYPE_BASE = 0,
        TEXTYPE_NORMAL,
        TEXTYPE_GLOSS = 1,
        TEXTYPE_GLOW,
        TEXTYPE_HAIR_LAYER = 2,
        TEXTYPE_HEIGHT,
        TEXTYPE_LOOKUP = 3,
        TEXTYPE_ENV,
        TEXTYPE_WRINKLES,
        TEXTYPE_MULTILAYER,
        TEXTYPE_SMOOTHSPEC,
        TEXTYPE_DISPLACEMENT,
        TEXTYPE_NOISE,
        TEXTYPE_COUNT,
    };

    // src: PC_PDB_2019
    enum EShaderPropertyFlag
    {
        BSSP_SPECULAR,
        BSSP_SKINNED,
        BSSP_FLAG_TEMP_REFRACTION,
        BSSP_VERTEX_ALPHA,
        BSSP_GRAYSCALE_TO_PALETTE_COLOR,
        BSSP_GRAYSCALE_TO_PALETTE_ALPHA,
        BSSP_FALLOFF,
        BSSP_ENVMAP,
        BSSP_FLAG_RGB_FALLOFF,
        BSSP_FLAG_CAST_SHADOWS,
        BSSP_FLAG_FACE,
        BSSP_FLAG_UI_MASK_RECTS,
        BSSP_FLAG_MODELSPACENORMALS,
        BSSP_FLAG_REFRACTION_CLAMP,
        BSSP_FLAG_MULTI_TEXTURE_LANDSCAPE,
        BSSP_FLAG_REFRACTION,
        BSSP_FLAG_REFRACTION_FALLOFF,
        BSSP_FLAG_EYEREFLECT,
        BSSP_FLAG_HAIRTINT,
        BSSP_FLAG_SCREENDOOR_ALPHA_FADE,
        BSSP_FLAG_LOCALMAP_CLEAR,
        BSSP_FLAG_SKIN_TINT,
        BSSP_FLAG_OWN_EMIT,
        BSSP_FLAG_PROJECTED_UV,
        BSSP_FLAG_MULTIPLE_TEXTURES,
        BSSP_FLAG_TESSELLATE,
        BSSP_FLAG_DECAL,
        BSSP_FLAG_DYNAMIC_DECAL,
        BSSP_FLAG_CHARACTER_LIGHT,
        BSSP_FLAG_EXTERNAL_EMITTANCE,
        BSSP_FLAG_SOFT_EFFECT,
        BSSP_FLAG_ZBUFFER_TEST,
        BSSP_FLAG_ZBUFFER_WRITE,
        BSSP_FLAG_LOD_LANDSCAPE,
        BSSP_FLAG_LOD_OBJECTS,
        BSSP_FLAG_NOFADE,
        BSSP_FLAG_TWO_SIDED,
        BSSP_FLAG_VERTEXCOLORS,
        BSSP_FLAG_GLOWMAP,
        BSSP_FLAG_TRANSFORM_CHANGED,
        BSSP_FLAG_DISMEMBERMENT_MEATCUFF,
        BSSP_FLAG_TINT,
        TGSP_FLAG_VERTEX_LIGHTING,
        TGSP_FLAG_UNIFORM_SCALE,
        TGSP_FLAG_FIT_SLOPE,
        TGSP_FLAG_BILLBOARD,
        BSSP_FLAG_LOD_LAND_BLEND,
        BSSP_FLAG_DISMEMBERMENT,
        BSSP_FLAG_WIREFRAME,
        BSSP_FLAG_WEAPON_BLOOD,
        BSSP_FLAG_HIDE_ON_LOCAL_MAP,
        BSSP_FLAG_PREMULT_ALPHA,
        BSSP_FLAG_VATS_TARGET,
        BSSP_FLAG_ANISOTROPIC_LIGHTING,
        BSSP_FLAG_SKEW_SPECULAR_ALPHA,
        BSSP_FLAG_MENU_SCREEN,
        BSSP_FLAG_MULTI_LAYER_PARALLAX,
        BSSP_FLAG_ALPHA_TEST,
        BSSP_FLAG_INVERTED_FADE_PATTERN,
        BSSP_FLAG_VATS_TARGET_DRAW_ALL,
        BSSP_FLAG_PIPBOY_SCREEN,
        BSSP_FLAG_TREE_ANIM,
        BSSP_FLAG_EFFECT_LIGHTING,
        BSSP_FLAG_REFRACTION_WRITES_DEPTH,
        BSSP_FLAG_COUNT,
    };

    virtual ~BSShaderProperty();
    virtual void *GetRenderPasses(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual void *GetRenderPasses_ShadowMapOrMask(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual void *GetRenderPasses_LocalMap(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual BSRenderPass *CreateVatsMaskRenderPass(BSGeometry *);
    virtual unsigned short GetNumberofPasses(BSGeometry *);
    virtual BSRenderPass *GetRenderDepthPass(BSGeometry *);
    virtual bool CanMerge(const BSShaderProperty *) const;
    virtual void SetMaterialAlpha(float);
    virtual float QMaterialAlpha() const;
    virtual const BSFixedString &GetRootName() const;
    virtual void ForEachTexture();
    virtual int QShader() const;
    virtual void ClearUnusedMaterialValues();
    virtual BSShaderProperty *ClarifyShader(BSGeometry *, bool, bool);
    virtual NiTexture *GetBaseTexture() const;
    virtual void *GetWaterFogPassList(BSGeometry *);
    virtual bool AcceptsEffectData() const;
    virtual void PrecacheTextures();
    virtual unsigned int DetermineUtilityShaderDecl() const;
    virtual unsigned int GetMaterialType() const;
    virtual void DoClearRenderPasses();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSShaderProperty *, NiCloningProcess &);
    void LoadBinary(NiStream &, BSShaderMaterial *);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void PostLinkObject(NiStream &);
    virtual bool SetupGeometry(BSGeometry *);
    void *GetDebugRenderPasses(BSGeometry *, unsigned int);
    bool GetFlag(unsigned int) const;
    void SetFlag(unsigned int, bool);
    void SetAlpha(float);
    float GetAlpha() const;
    const BSFadeNode *QFadeNode() const;
    BSFadeNode *GetFadeNode() const;
    BSShaderPropertyLightData *QLightData();
    const BSShaderPropertyLightData *QLightData() const;
    void ClearRenderPasses();
    void SetMaterial(BSShaderMaterial *, bool);
    void SetTexCoordOffset(const NiPoint2 &);
    void SetTexCoordScale(const NiPoint2 &);
    static void SetMotionBlurRecurse(NiAVObject *, bool);
    static bool SetFlagRecurse(NiAVObject *, int, bool, bool, int);
    static int MakePassState(unsigned int, unsigned int);
    static bool ProcessFadingLODFeature(float, float, float, float, float &, int &);
    static bool ProcessFadingLODFeature(float, float, float, float &);
    static bool ProcessLODFeature(float, float, float, int &);

    float fAlpha;   // 0x28
    int iLastRenderPassState;   // 0x2c
    unsigned __int64 ulFlags;   // 0x30
    __declspec(align(8)) uint8_t kRenderPassList[0x8];   // BSShaderProperty::RenderPassArray, 0x38
    __declspec(align(8)) uint8_t kDebugRenderPassList[0x8];   // BSShaderProperty::RenderPassArray, 0x40
    BSFadeNode *pFadeNode;   // 0x48
    BSEffectShaderData *pEffectData;   // 0x50
    BSShaderMaterial *pMaterial;   // 0x58
    unsigned int uiLastAccumTime;   // 0x60
    float fLODFade;   // 0x64
    BSNonReentrantSpinLock ClearRenderPassesLock;   // 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void *GetSilhouetteRenderPass(BSGeometry *);
    void SetFlags(unsigned __int64);
    float GetFadeAlpha() const;
    const BSEffectShaderData *QEffectShaderData() const;
    void SetPreRegisteredMaterial(BSShaderMaterial *);
    BSShaderMaterial *GetWritableMaterial();
    static void ToggleMotionBlurRecurse(NiAVObject *);
    void SetLastAccumTime(unsigned int);
};   // 0x70
