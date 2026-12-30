// Functions of bsshader/shaders/BSLightingShaderProperty in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <new>
#include "shared/BSShader.h"
#include "NiExtraData.h"
#include "types/BSLight.h"
#include "types/BSLightingShaderMaterialBase.h"
#include "types/NiCamera.h"
#include "shared/NiColor.h"
#include "types/ShadowSceneNode.h"
#include "types/NiRTTI.h"
#include "types/NiParticles.h"

// @f4 0x1427cd790  bsshader/shaders/BSLightingShaderProperty.cpp:1211
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSLightingShaderProperty_GetRenderPasses {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern void operator_delete_array(void* apPtr); // operator delete[]

class BSGeometry;
class BSRenderPass;
class BSShaderProperty;

// The per-thread memory context of the allocator.
extern __declspec(thread) unsigned int etMemContextS;

// Tags allocations made in its scope.
struct MemoryContextScope {
    unsigned int uiPrevious;
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

namespace BSGraphics {
class Renderer {
public:
    void CleanupCommandBuffer(char* apBuffer);
};
}


class BSUtilityShader : public BSShader {
public:
    void* CreateCommandBuffer(BSRenderPass* apCurrentPass);
};

class BSDFPrePassShader : public BSShader {
public:
    void* CreateCommandBuffer(BSRenderPass* apCurrentPass);
};

class BSMergeInstancedTriShape;
class NiObjectNET : public NiRefObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
};


class NiAVObject : public NiObjectNET {
public:
    bool GetFlag(unsigned int auiBit) const { return ((m_uFlags >> auiBit) & 1) != 0; }

    unsigned char objectData[0x70 - 0x10];
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    unsigned char boundData[0x108 - 0xc0];
    unsigned __int64 m_uFlags;
};

class NiAlphaProperty {
public:
    bool GetAlphaBlending() const { return (m_uFlags & 1) != 0; }
    bool GetAlphaTesting() const { return ((m_uFlags >> 9) & 1) != 0; }
    unsigned int GetSrcBlendMode() const { return m_uFlags & 0x1e; }
    unsigned int GetDestBlendMode() const { return m_uFlags & 0x1e0; }

    unsigned char propertyData[0x28];
    unsigned short m_uFlags;
    unsigned char m_ucAlphaTestRef;
};

class BSFadeNode : public NiAVObject {
public:
    unsigned char nodeData[0x11c - 0x110];
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
    unsigned char fadeData[0x1a0 - 0x120];
    float fCurrentFade;
    float fCurrentDecalFade;
    float fBoundRadius;
    float fTimeSinceUpdate;
    int iFrameCounter;
    float fPreviousMaxA;
    float fCurrentShaderLODLevel;
    float fPreviousShaderLODLevel;
};


class NiTexture;
class BSEffectShaderData {
public:
    unsigned char effectData[0x20];
    NiTexture* spEnvironmentTexture;
    unsigned char colorData[0x74 - 0x28];
    unsigned int uiBlendMode;
    unsigned char clampData[0x7d - 0x78];
    bool bFalloff;
    bool bFalloffColor;
    bool bGrayscaleToPaletteAlpha;
    bool bSoft;
    bool bNoAlphaTest;
    bool bGrayscaleToPaletteColor;
    bool bAlphaBlend;
};

class BSGeometry : public NiAVObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void IsNode() const;
    virtual void IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody() const;
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LinkObject();
    virtual void unresolved_vfunc_28();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void GetBlockAllocationSize() const;
    virtual void PostLinkObject();
    virtual void GetStreamableRTTI() const;
    virtual void SetGroup();
    virtual void GetGroup() const;
    virtual void IsNiControllerManager();
    virtual void unresolved_vfunc_39();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void unresolved_vfunc_44();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual void GetSegmentData() const;
    virtual void SetSegmentData();
    virtual void GetRenderableTris();
    virtual void GetRenderableTrisForLOD();
    virtual BSMergeInstancedTriShape* IsBSMergeInstancedTriShape();
    unsigned __int64 GetVertexDesc() const;
    NiAlphaProperty* GetAlphaProperty() const { return spProperties[0]; }

    unsigned char geometryData[0x130 - 0x110];
    NiAlphaProperty* spProperties[2];
    unsigned char vertexData[0x158 - 0x140];
    unsigned char ucType;
    unsigned char renderData[7];
    unsigned int uiNumTriangles;
};

class BSMergeInstancedTriShape : public BSGeometry {
public:
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;
};

class BSMeshLODTriShape : public BSGeometry {
public:
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;
};


class BSRenderPass {
public:
    void SetLights(unsigned char aucNumLights, BSLight** appSceneLights);

    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    unsigned char passData[0x30 - 0x20];
    BSLight** ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint;
    unsigned char ucExtraParam;
    unsigned char ucLODMode;
    bool b1stPerson;
    unsigned char ucNumLights;
};

class BSShaderAccumulator {
public:
    unsigned char accumulatorData[0x10];
    NiCamera* m_pkCamera;
    unsigned char sortData[0xb0 - 0x18];
    bool b1stPerson;
    bool bDepthPrePass;
};

class BSShaderProperty : public NiRefObject {
public:
    class RenderPassArray {
    public:
        BSRenderPass* Add(BSShader*, BSShaderProperty*, BSGeometry*, unsigned int, unsigned char = 0,
                          BSLight* = 0, BSLight* = 0, BSLight* = 0, BSLight* = 0);
        void Clear();
        void ClearAfter(BSRenderPass* apStart);
        BSRenderPass* Replace(BSRenderPass* apPass, BSShader* apShader, BSShaderProperty* apShaderProperty, BSGeometry* apGeometry,
                              unsigned int auiPassEnum);

        BSRenderPass* pPassList;
    };
    enum EShaderPropertyFlag {
        BSSP_SPECULAR = 0,
        BSSP_SKINNED = 1,
        BSSP_TEMP_REFRACTION = 2,
        BSSP_GREYSCALE_TO_PALETTE_COLOR = 4,
        BSSP_ENVIRONMENT_MAPPING = 7,
        BSSP_FACE = 10,
        BSSP_MODEL_SPACE_NORMALS = 12,
        BSSP_NON_PROJECTIVE_SHADOWS = 13,
        BSSP_LANDSCAPE = 14,
        BSSP_REFRACTION = 15,
        BSSP_REFRACTION_FALLOFF = 16,
        BSSP_EYE_ENVIRONMENT_MAPPING = 17,
        BSSP_HAIR = 18,
        BSSP_SCREENDOOR_ALPHA_FADE = 19,
        BSSP_LOCALMAP_HIDE_SECRET = 20,
        BSSP_SKIN_TINT = 21,
        BSSP_PROJECTED_UV = 23,
        BSSP_EXTERNAL_EMITTANCE = 25,
        BSSP_DECAL = 26,
        BSSP_DYNAMIC_DECAL = 27,
        BSSP_PARALLAX_OCCLUSION = 28,
        BSSP_LOD_LANDSCAPE = 33,
        BSSP_LOD_OBJECTS = 34,
        BSSP_NO_FADE = 35,
        BSSP_VERTEX_COLORS = 37,
        BSSP_GLOW_MAP = 38,
        BSSP_ADDITIONAL_ALPHA_MASK = 40,
        BSSP_MULTI_INDEX_SNOW = 41,
        BSSP_NO_LOD_LAND_BLEND = 46,
        BSSP_WEAPON_BLOOD = 49,
        BSSP_ANISOTROPIC_LIGHTING = 53,
        BSSP_ENVMAP_LIGHT_FADE = 54,
        BSSP_MENU_SCREEN = 55,
        BSSP_MULTI_LAYER_PARALLAX = 56,
        BSSP_PIPBOY_SCREEN = 60,
        BSSP_TREE_ANIM = 61
    };

    virtual const NiRTTI* GetRTTI() const;
    virtual void IsNode() const;
    virtual void IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody() const;
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LinkObject();
    virtual void unresolved_vfunc_28();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void GetBlockAllocationSize() const;
    virtual void PostLinkObject();
    virtual void GetStreamableRTTI() const;
    virtual void SetGroup();
    virtual void GetGroup() const;
    virtual void IsNiControllerManager();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void Update();
    virtual void SetupGeometry();
    virtual RenderPassArray* GetRenderPasses(BSGeometry* apGeom, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator);
    virtual RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual RenderPassArray* GetRenderPasses_LocalMap(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry*);
    virtual unsigned short GetNumberofPasses(BSGeometry* apGeom);
    virtual BSRenderPass* GetRenderDepthPass(BSGeometry*);
    virtual bool CanMerge(const BSShaderProperty* apProp);
    virtual void SetMaterialAlpha(float);
    virtual float QMaterialAlpha() const;

    static int MakePassState(unsigned int auiShadowAccumFlags, unsigned int auiRenderMode) { return (auiRenderMode << 8) | auiShadowAccumFlags; }

protected:
    static bool ProcessFadingLODFeature(float afCurrentLod, float afPreviousLOD, float afFadeStart, float afFadeEnd, float& afFadeAmount,
                                        int& aiLastRenderPassState);
    static bool ProcessFadingLODFeature(float afCurrentLod, float afFadeStart, float afFadeEnd, float& afFadeAmount);

public:
    unsigned char propertyData[0x28 - 0x10];
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSLightingShaderMaterialBase* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    unsigned int ClearRenderPassesLock;
};

static inline bool TestFlag(unsigned __int64 aulFlags, BSShaderProperty::EShaderPropertyFlag aeFlag)
{
    return (aulFlags & (1ui64 << aeFlag)) != 0;
}

static inline unsigned __int64 FlagMask(BSShaderProperty::EShaderPropertyFlag aeFlag)
{
    return 1ui64 << aeFlag;
}

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSShader* BSEffectShader_pInstance;
extern BSUtilityShader* BSUtilityShader_pInstance;
extern BSDFPrePassShader* BSDFPrePassShader_pInstance;
extern BSFadeNode* BSFadeNode_spNullFadeNode;
extern bool BSShaderManager_St_bLiteBrite, BSFadeNode_bFadeEnabled, BSShaderManager_bUseDepthBias;
extern float BSLightingShaderProperty_fDecalLODFadeStart, BSLightingShaderProperty_fDecalLODFadeEnd, fDefaultRefractionLODFadeStart_uValue_str, fDefaultRefractionLODFadeEnd_uValue_str;
extern const NiRTTI BSGrassShaderProperty_ms_RTTI, BSMeshLODTriShape_ms_RTTI, BSTriShape_ms_RTTI, BSSubIndexTriShape_ms_RTTI;
extern void* BSShaderManager_St_spClipVolumeGeom_m_pObject;
extern unsigned int S19_BSLightingShaderProperty;
extern BSFixedString strBoneTintingED_BSLightingShaderProperty;
extern void atexit_BSLightingShaderProperty_GetRenderPasses_strBoneTintingED();

class BSLightingShaderProperty : public BSShaderProperty {
public:
    virtual RenderPassArray* GetRenderPasses(BSGeometry* apGeom, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator);
    void GetRenderPasses_Forward(BSGeometry* apGeom, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator);

    float kProjectedUVParams[4];
    float kProjectedUVColor[4];
    RenderPassArray kDepthMapRenderPassListA[3];
    BSRenderPass* pDepthRenderPass;
    RenderPassArray kForwardPassList;
    NiColor* pEmitColor;
    void* rootName;
    float fEmitColorScale;
    float fForcedDarkness;
    float fSpecularLODFade;
    float fEnvmapLODFade;
    unsigned int uiBaseTechniqueID;
    unsigned int ClearCommandBufferCount;
    unsigned short usDebugTintIndex;
    unsigned short uiStencilRef;
};

// src: shared symbol map 0x1427cd790
BSShaderProperty::RenderPassArray* BSLightingShaderProperty::GetRenderPasses(
    BSGeometry* apGeom, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator)
{
    MemoryContextScope kMemoryContext(0x1c);
    if (auiRenderMode == 0x15 || auiRenderMode == 0) {
        GetRenderPasses_Forward(apGeom, auiRenderMode, apAccumulator);
        return &kForwardPassList;
    }
    if (auiRenderMode == 0x18 || auiRenderMode == 0x12) {
        const unsigned __int64 flags = ulFlags;
        const unsigned __int64 decals = FlagMask(BSSP_DECAL) | FlagMask(BSSP_DYNAMIC_DECAL);
        const unsigned __int64 refraction = FlagMask(BSSP_REFRACTION) | FlagMask(BSSP_TEMP_REFRACTION);
        bool draw = !(TestFlag(flags, BSSP_LOCALMAP_HIDE_SECRET) && !BSShaderManager_St_bLiteBrite && auiRenderMode != 0x12);
        if (((!pFadeNode->GetFlag(15) && BSFadeNode_bFadeEnabled && pFadeNode->fCurrentFade <= 0.0f) ||
             QMaterialAlpha() == 0.0f || !draw || fLODFade == 0.0f) && !(flags & decals)) {
            kRenderPassList.Clear();
            return &kRenderPassList;
        }
        NiAlphaProperty* alpha = apGeom->GetAlphaProperty();
        if (alpha && alpha->GetAlphaBlending() && !(flags & decals)) {
            kRenderPassList.Clear();
            return &kRenderPassList;
        }
        RenderPassArray* passes = &kRenderPassList;
        if (!passes->pPassList)
            passes->Add(0, 0, 0, 0);
        BSRenderPass* pass = passes->pPassList;
        BSRenderPass* next = pass->pNext;
        if (TestFlag(flags, BSSP_LOCALMAP_HIDE_SECRET) && auiRenderMode == 0x12) {
            passes->Clear();
            pass = passes->Add(0, this, apGeom, apGeom->uiNumTriangles * 3);
            pass->eAccumulationHint = 25;
            return passes;
        }

        unsigned int lodChanged = 0;
        unsigned char lod = 3;
        float fade = 1.0f;
        if (!apAccumulator->b1stPerson) {
            if (!(flags & decals))
                fade = pFadeNode->fCurrentFade;
            else
                fade = pFadeNode->fCurrentDecalFade;
            if (apGeom->GetFlag(12) && !(flags & decals)) {
                lodChanged = pFadeNode->GetFlag(31);
                lod = pFadeNode->ucCurrentMeshLODLevel;
                if (pass->ucLODMode != lod)
                    lodChanged = 1;
            }
            float current = pFadeNode->fCurrentShaderLODLevel;
            float previous = pFadeNode->fPreviousShaderLODLevel;
            if ((flags & decals) && !(flags & FlagMask(BSSP_NO_FADE))) {
                if (pFadeNode == BSFadeNode_spNullFadeNode) {
                    float distance = (apGeom->m_kWorldBound.m_kCenter - apAccumulator->m_pkCamera->m_kWorld.m_Translate).Length()
                                     - apGeom->m_kWorldBound.m_fRadius;
                    distance *= 1.0f / 30000.0f;
                    if (distance > 1.0f)
                        distance = 1.0f;
                    else if (distance < 0.0f)
                        distance = 0.0f;
                    float fdecalFade = 1.0f;
                    if (!ProcessFadingLODFeature(distance, BSLightingShaderProperty_fDecalLODFadeStart, BSLightingShaderProperty_fDecalLODFadeEnd, fdecalFade))
                        fade = 0.0f;
                    else
                        fade *= fdecalFade;
                } else {
                    float fdecalFade;
                    if (!ProcessFadingLODFeature(current, previous, BSLightingShaderProperty_fDecalLODFadeStart, BSLightingShaderProperty_fDecalLODFadeEnd, fdecalFade, iLastRenderPassState))
                        fade = 0.0f;
                    else
                        fade *= fdecalFade;
                }
                if (fade == 0.0f) {
                    passes->Clear();
                    return passes;
                }
            }
            if ((flags & refraction) && !(flags & FlagMask(BSSP_NO_FADE))) {
                if (fade > 0.0f)
                    fade = 1.0f;
                if (!ProcessFadingLODFeature(current, previous, fDefaultRefractionLODFadeStart_uValue_str, fDefaultRefractionLODFadeEnd_uValue_str, fEnvmapLODFade, iLastRenderPassState))
                    return 0;
            }
        }

        float materialAlpha = pMaterial->fMaterialAlpha;
        if (!apGeom->GetAlphaProperty() && materialAlpha >= 1.0f)
            materialAlpha = 1.0f;
        float newAlpha = materialAlpha * fade * fLODFade;
        bool transparent = newAlpha < 1.0f;
        iLastRenderPassState = (newAlpha != fAlpha || (transparent ^ (fAlpha < 1.0f))) ? 0x7fffffff : iLastRenderPassState;
        fAlpha = newAlpha;
        if (pass->pShader == BSDFPrePassShader_pInstance && !lodChanged && iLastRenderPassState != 0x7fffffff)
            return passes;

        iLastRenderPassState = MakePassState(0, auiRenderMode);
        bool useTreeTechnique = GetRTTI() == &BSGrassShaderProperty_ms_RTTI &&
                                (!(flags & FlagMask(BSSP_TREE_ANIM)) || !(flags & FlagMask(BSSP_PIPBOY_SCREEN)));
        bool useAlpha = transparent || (alpha && alpha->GetAlphaBlending());
        bool oneBlend = false;
        if (useAlpha && alpha)
            oneBlend = !alpha->GetSrcBlendMode() || !alpha->GetDestBlendMode();

        if (flags & refraction) {
            unsigned int technique = 2;
            if (!(flags & FlagMask(BSSP_MODEL_SPACE_NORMALS))) technique = 0x1a;
            if (flags & FlagMask(BSSP_VERTEX_COLORS)) technique |= 1;
            if (flags & FlagMask(BSSP_SKINNED)) technique |= 4;
            technique |= 0x200;
            if (flags & FlagMask(BSSP_REFRACTION_FALLOFF)) technique |= 0x400;
            if (flags & FlagMask(BSSP_NON_PROJECTIVE_SHADOWS)) technique |= 0x800;
            if (apGeom->IsBSMergeInstancedTriShape()) technique |= 0xa00000;
            pass = passes->Replace(pass, BSUtilityShader_pInstance, this, apGeom, technique);
            pass->SetLights(0, 0);
            pass->eAccumulationHint = 5;
            if (pass->pCommandBuffer) {
                BSGraphics_gRenderer.CleanupCommandBuffer(pass->pCommandBuffer);
                operator_delete_array(pass->pCommandBuffer);
            }
            pass->pCommandBuffer = static_cast<char*>(BSUtilityShader_pInstance->CreateCommandBuffer(pass));
            next = pass->pNext;
        } else {
            if (apAccumulator->b1stPerson && !(flags & decals)) {
                unsigned int depth = 2;
                if (flags & FlagMask(BSSP_VERTEX_COLORS)) depth = 3;
                if (flags & FlagMask(BSSP_SKINNED)) depth |= 4;
                if (!(flags & FlagMask(BSSP_MODEL_SPACE_NORMALS))) depth |= 0x18;
                depth |= 0x1000;
                if (apGeom->IsBSMergeInstancedTriShape()) depth |= 0xa00000;
                pass->b1stPerson = true;
                pass = passes->Replace(pass, BSUtilityShader_pInstance, this, apGeom, depth);
                pass->SetLights(0, 0);
                next = pass->pNext;
                pass->eAccumulationHint = 6;
                pass->b1stPerson = true;
            } else if (apAccumulator->b1stPerson)
                pass->b1stPerson = true;

            unsigned int technique = 0x2002;
            if (!(flags & FlagMask(BSSP_MODEL_SPACE_NORMALS))) technique = 0x1a;
            if (flags & FlagMask(BSSP_SKINNED)) technique |= 4;
            if (flags & FlagMask(BSSP_VERTEX_COLORS)) technique |= 1;
            if (flags & FlagMask(BSSP_LANDSCAPE)) technique |= 0x20;
            if (flags & FlagMask(BSSP_NO_LOD_LAND_BLEND)) technique |= 0x2000000;
            if (flags & FlagMask(BSSP_LOD_LANDSCAPE)) technique |= 0x200;
            if (((flags & FlagMask(BSSP_LOD_OBJECTS)) || (flags & FlagMask(BSSP_LOD_LANDSCAPE))) && BSShaderManager_St_spClipVolumeGeom_m_pObject)
                technique |= 0x20000000;

            if (!(S19_BSLightingShaderProperty & 1)) {
                S19_BSLightingShaderProperty |= 1;
                new (&strBoneTintingED_BSLightingShaderProperty) BSFixedString("BTED");
                atexit(atexit_BSLightingShaderProperty_GetRenderPasses_strBoneTintingED);
            }
            if ((flags & FlagMask(BSSP_SKINNED)) && apGeom->GetExtraData(strBoneTintingED_BSLightingShaderProperty)) technique |= 0x40000000;
            if (flags & FlagMask(BSSP_TREE_ANIM)) technique |= 0x400;
            if (apGeom->GetAlphaProperty() && apGeom->GetAlphaProperty()->GetAlphaTesting()) technique |= 0x100;
            if (flags & FlagMask(BSSP_GLOW_MAP)) technique |= 0x4000;
            if (flags & FlagMask(BSSP_MENU_SCREEN)) technique |= 0x10000;
            if (flags & FlagMask(BSSP_PIPBOY_SCREEN)) technique |= 0x800000;
            if (flags & FlagMask(BSSP_PARALLAX_OCCLUSION)) technique |= 0x1000;
            if ((flags & FlagMask(BSSP_FACE)) && (apGeom->GetVertexDesc() & 0x4010000000000000ui64)) technique |= 0x80000040;
            if (flags & FlagMask(BSSP_HAIR)) technique |= 0x20000;
            if (flags & FlagMask(BSSP_SKIN_TINT)) technique |= 0x40000;
            if (flags & FlagMask(BSSP_ENVMAP_LIGHT_FADE)) technique |= 0x10800;
            if ((flags & FlagMask(BSSP_EXTERNAL_EMITTANCE)) && (flags & (1ui64 << 47))) technique |= 0x280040;
            if (flags & FlagMask(BSSP_ADDITIONAL_ALPHA_MASK)) technique |= 0x400040;
            if (useTreeTechnique) technique |= 0x80;
            if ((flags & FlagMask(BSSP_GREYSCALE_TO_PALETTE_COLOR)) && !(flags & FlagMask(BSSP_FACE)) && !(flags & FlagMask(BSSP_SKIN_TINT)))
                technique |= 0x4000000;
            if (pEffectData && pEffectData->spEnvironmentTexture) technique |= 0x1000000;
            if (apGeom->ucType == 15)
                technique |= 0x10000140;
            else if (apGeom->IsBSMergeInstancedTriShape())
                technique |= 0x18000000;

            pass->pShader = BSDFPrePassShader_pInstance;
            pass->pShaderProperty = this;
            pass->pGeometry = apGeom;
            pass->ucLODMode = lod;
            if ((flags & decals) && (!oneBlend || (flags & FlagMask(BSSP_WEAPON_BLOOD)))) {
                if (useAlpha || fAlpha < 1.0f) {
                    pass->eAccumulationHint = 3;
                    technique |= 0x8000;
                } else {
                    pass->eAccumulationHint = 2;
                }
            } else if (flags & FlagMask(BSSP_LOD_LANDSCAPE)) {
                pass->eAccumulationHint = 7;
            } else if (!(flags & FlagMask(BSSP_LOD_OBJECTS))) {
                pass->eAccumulationHint = 0;
            }
            if (fAlpha < 1.0f && pass->eAccumulationHint != 3)
                technique |= 0x1000000;
            pass->uiPassEnum = technique;
            if (!apAccumulator->b1stPerson) {
                if (pass->pCommandBuffer) {
                    BSGraphics_gRenderer.CleanupCommandBuffer(pass->pCommandBuffer);
                    operator_delete_array(pass->pCommandBuffer);
                }
                pass->pCommandBuffer = static_cast<char*>(BSDFPrePassShader_pInstance->CreateCommandBuffer(pass));
            }
            bool merged = (technique & 0x10000000) && (technique & 0x8000000);
            unsigned int excluded = 0x23480684 | (merged ? 0 : 0x10000000);
            if (pass->eAccumulationHint != 3 && !(technique & excluded) && apAccumulator->bDepthPrePass) {
                unsigned int triangles;
                BSMergeInstancedTriShape* shape = apGeom->IsBSMergeInstancedTriShape();
                if (shape)
                    triangles = shape->ucType == 5 ? shape->GetNumPrimitivesAtLodMode(lod) : shape->uiNumTriangles;
                else if (apGeom->GetRTTI() == &BSMeshLODTriShape_ms_RTTI)
                    triangles = static_cast<BSMeshLODTriShape*>(apGeom)->GetNumPrimitivesAtLodMode(lod);
                else if (apGeom->GetRTTI() == &BSTriShape_ms_RTTI || apGeom->GetRTTI() == &BSSubIndexTriShape_ms_RTTI)
                    triangles = apGeom->uiNumTriangles;
                else
                    goto afterDepth; // Unsupported shapes skip the index count and depth pass.
                unsigned int indices = triangles * 3;
                if (indices) {
                    BSRenderPass* depth = passes->Replace(next, 0, this, apGeom, indices);
                    unsigned int hint = alpha && alpha->GetAlphaTesting() ? 26 : 25;
                    depth->eAccumulationHint = static_cast<unsigned char>(hint);
                    unsigned int extra = pass->eAccumulationHint == 2 && BSShaderManager_bUseDepthBias ? 1 : 0;
                    depth->ucExtraParam = static_cast<unsigned char>(extra);
                    pass = depth;
                    next = pass->pNext;
                }
            }
        afterDepth:
            if (flags & FlagMask(BSSP_MULTI_INDEX_SNOW)) {
                pass = passes->Replace(next, BSUtilityShader_pInstance, this, apGeom, 0x400000);
                pass->eAccumulationHint = 0;
                pass->ucLODMode = lod;
                next = pass->pNext;
            }
        }

        BSEffectShaderData* effect = pEffectData;
        if (effect && !(flags & FlagMask(BSSP_EYE_ENVIRONMENT_MAPPING))) {
            unsigned int technique = 0x204;
            if (flags & FlagMask(BSSP_VERTEX_COLORS)) technique = 0x205;
            if (flags & FlagMask(BSSP_SKINNED)) technique |= 2;
            if (!(flags & FlagMask(BSSP_MODEL_SPACE_NORMALS))) technique |= 0x800000;
            if (effect->bFalloff) technique |= 0x2000;
            if (effect->bFalloffColor) technique |= 0x4000;
            if (effect->bGrayscaleToPaletteAlpha) technique |= 0x8000;
            if (effect->bSoft) technique |= 0x800;
            if (!effect->bNoAlphaTest && alpha && alpha->GetAlphaTesting()) technique |= 0x20000;
            if (effect->bGrayscaleToPaletteColor) technique |= 0x400;
            if (!effect->uiBlendMode) technique |= 0x20;
            pass = passes->Replace(next, BSEffectShader_pInstance, this, apGeom, technique);
            pass->eAccumulationHint = fade < 1.0f || effect->bAlphaBlend ? 1 : 0;
            pass->ucLODMode = lod;
            pass->SetLights(0, 0);
            next = pass->pNext;
        }
        if (apGeom->GetFlag(12) && pFadeNode->cMeshLODFadingLevel != 2 && !(flags & decals)) {
            unsigned char meshLOD = pFadeNode->ucCurrentMeshLODLevel | 0x80;
            BSRenderPass* current = passes->pPassList;
            if (current) {
                pass = passes->Replace(next, current->pShader, this, current->pGeometry, current->uiPassEnum);
                pass->SetLights(current->ucNumLights, current->ppSceneLights);
                pass->ucExtraParam = current->ucExtraParam;
                pass->uiPassEnum |= 0x1000000;
                pass->ucLODMode = meshLOD;
            }
        }
        passes->ClearAfter(pass);
        return passes;
    }
    return &kRenderPassList;
}
}   // namespace ns_BSLightingShaderProperty_GetRenderPasses
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1427ce4e0  bsshader/shaders/BSLightingShaderProperty.cpp:1789
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSLightingShaderProperty_GetRenderPasses_Forward {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern void operator_delete_array(void* apPtr); // operator delete[]

class BSGeometry;
class BSRenderPass;
class BSShaderProperty;

// The per-thread memory context of the allocator.
extern __declspec(thread) unsigned int etMemContextS;

// Tags allocations made in its scope.
struct MemoryContextScope {
    unsigned int uiPrevious;
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

namespace BSGraphics {
class Renderer {
public:
    void CleanupCommandBuffer(char* apBuffer);
};
}


class BSUtilityShader : public BSShader {
public:
    void* CreateCommandBuffer(BSRenderPass* apCurrentPass);
};



class NiAVObject : public NiRefObject {
public:
    bool GetFlag(unsigned int auiBit) const { return ((m_uFlags >> auiBit) & 1) != 0; }

    unsigned char objectData[0x70 - 0x10];
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    unsigned char boundData[0x108 - 0xc0];
    unsigned __int64 m_uFlags;
};

class NiAlphaProperty {
public:
    bool GetAlphaBlending() const { return (m_uFlags & 1) != 0; }
    bool GetAlphaTesting() const { return ((m_uFlags >> 9) & 1) != 0; }
    unsigned int GetSrcBlendMode() const { return m_uFlags & 0x1e; }
    unsigned int GetDestBlendMode() const { return m_uFlags & 0x1e0; }

    unsigned char propertyData[0x28];
    unsigned short m_uFlags;
    unsigned char m_ucAlphaTestRef;
};

class BSShaderPropertyLightData {
public:
    unsigned int CreateActiveLightList(BSLight** const apLights, unsigned int auiLightArraySize, ShadowSceneNode* apSSN, bool abShadowDir);

    unsigned int uiLightListFence;
    unsigned int uiShadowAccumFlags;
    unsigned int uiLightListChanged;
};

class BSFadeNode : public NiAVObject {
public:
    unsigned char nodeData[0x11c - 0x110];
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
    unsigned char fadeData[0x140 - 0x120];
    BSShaderPropertyLightData kLightData;
    unsigned char lightList[0x1a0 - 0x14c];
    float fCurrentFade;
    float fCurrentDecalFade;
    float fBoundRadius;
    float fTimeSinceUpdate;
    int iFrameCounter;
    float fPreviousMaxA;
    float fCurrentShaderLODLevel;
    float fPreviousShaderLODLevel;
};


class NiTexture;
class BSEffectShaderData {
public:
    unsigned char effectData[0x20];
    NiTexture* spEnvironmentTexture;
    unsigned char colorData[0x74 - 0x28];
    unsigned int uiBlendMode;
    unsigned char clampData[0x7d - 0x78];
    bool bFalloff;
    bool bFalloffColor;
    bool bGrayscaleToPaletteAlpha;
    bool bSoft;
    bool bNoAlphaTest;
    bool bGrayscaleToPaletteColor;
};

class BSGeometry : public NiAVObject {
public:
    NiAlphaProperty* GetAlphaProperty() const { return spProperties[0]; }

    unsigned char geometryData[0x130 - 0x110];
    NiAlphaProperty* spProperties[2];
};


class BSRenderPass {
public:
    void SetLights(unsigned char aucNumLights, BSLight** appSceneLights);

    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    unsigned char passData[0x30 - 0x20];
    BSLight** ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint;
    unsigned char ucExtraParam;
    unsigned char ucLODMode;
    unsigned char ucPad;
    unsigned char ucNumLights;
};

class BSShaderAccumulator {
public:
    unsigned char accumulatorData[0x10];
    NiCamera* m_pkCamera;
    unsigned char sortData[0xb0 - 0x18];
    bool b1stPerson;
    unsigned char batchData[0x558 - 0xb1];
    ShadowSceneNode* pActiveShadowSceneNode;
};

class BSShaderProperty : public NiRefObject {
public:
    class RenderPassArray {
    public:
        void Clear();
        void ClearAfter(BSRenderPass* apStart);
        BSRenderPass* Replace(BSRenderPass* apPass, BSShader* apShader, BSShaderProperty* apShaderProperty, BSGeometry* apGeometry,
                              unsigned int auiPassEnum);

        BSRenderPass* pPassList;
    };
    // src: modding community (the NIF shader flag names, by bit)
    enum EShaderPropertyFlag {
        BSSP_SPECULAR = 0,
        BSSP_SKINNED = 1,
        BSSP_TEMP_REFRACTION = 2,
        BSSP_GREYSCALE_TO_PALETTE_COLOR = 4,
        BSSP_ENVIRONMENT_MAPPING = 7,
        BSSP_FACE = 10,
        BSSP_MODEL_SPACE_NORMALS = 12,
        BSSP_LANDSCAPE = 14,
        BSSP_REFRACTION = 15,
        BSSP_EYE_ENVIRONMENT_MAPPING = 17,
        BSSP_HAIR = 18,
        BSSP_SCREENDOOR_ALPHA_FADE = 19,
        BSSP_LOCALMAP_HIDE_SECRET = 20,
        BSSP_SKIN_TINT = 21,
        BSSP_PROJECTED_UV = 23,
        BSSP_DECAL = 26,
        BSSP_DYNAMIC_DECAL = 27,
        BSSP_LOD_LANDSCAPE = 33,
        BSSP_LOD_OBJECTS = 34,
        BSSP_NO_FADE = 35,
        BSSP_VERTEX_COLORS = 37,
        BSSP_GLOW_MAP = 38,
        BSSP_NO_LOD_LAND_BLEND = 46,
        BSSP_WEAPON_BLOOD = 49,
        BSSP_ANISOTROPIC_LIGHTING = 53,
        BSSP_MENU_SCREEN = 55,
        BSSP_MULTI_LAYER_PARALLAX = 56,
        BSSP_PIPBOY_SCREEN = 60,
        BSSP_TREE_ANIM = 61
    };

    virtual void GetRTTI() const;
    virtual void IsNode() const;
    virtual void IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody() const;
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LinkObject();
    virtual void unresolved_vfunc_28();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void GetBlockAllocationSize() const;
    virtual void PostLinkObject();
    virtual void GetStreamableRTTI() const;
    virtual void SetGroup();
    virtual void GetGroup() const;
    virtual void IsNiControllerManager();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void Update();
    virtual void SetupGeometry();
    virtual RenderPassArray* GetRenderPasses(BSGeometry* apGeom, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator);
    virtual RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual RenderPassArray* GetRenderPasses_LocalMap(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry*);
    virtual unsigned short GetNumberofPasses(BSGeometry* apGeom);
    virtual BSRenderPass* GetRenderDepthPass(BSGeometry*);
    virtual bool CanMerge(const BSShaderProperty* apProp);
    virtual void SetMaterialAlpha(float);
    virtual float QMaterialAlpha() const;
    virtual void GetRootName() const;
    virtual int ForEachTexture();
    virtual int QShader() const;
    virtual void ClearUnusedMaterialValues();
    virtual BSShaderProperty* ClarifyShader(BSGeometry*, bool, bool);
    virtual void GetBaseTexture() const;
    virtual void unresolved_vfunc_58();
    virtual bool AcceptsEffectData() const;
    virtual void unresolved_vfunc_60();
    virtual unsigned int DetermineUtilityShaderDecl() const;

    BSShaderPropertyLightData* GetLightData() { return pFadeNode ? &pFadeNode->kLightData : 0; }
    static int MakePassState(unsigned int auiShadowAccumFlags, unsigned int auiRenderMode) { return (auiRenderMode << 8) | auiShadowAccumFlags; }

protected:
    static bool ProcessFadingLODFeature(float afCurrentLod, float afPreviousLOD, float afFadeStart, float afFadeEnd, float& afFadeAmount,
                                        int& aiLastRenderPassState);
    static bool ProcessFadingLODFeature(float afCurrentLod, float afFadeStart, float afFadeEnd, float& afFadeAmount);

public:
    unsigned char propertyData[0x28 - 0x10];
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSLightingShaderMaterialBase* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    unsigned int ClearRenderPassesLock;
};

static inline bool TestFlag(unsigned __int64 aulFlags, BSShaderProperty::EShaderPropertyFlag aeFlag)
{
    return (aulFlags & (1ui64 << aeFlag)) != 0;
}

static inline unsigned __int64 FlagMask(BSShaderProperty::EShaderPropertyFlag aeFlag)
{
    return 1ui64 << aeFlag;
}

extern BSGraphics::Renderer BSGraphics_gRenderer;
// The lighting, effect and utility shaders.
extern BSShader* BSLightingShader_pInstance;
extern BSShader* BSEffectShader_pInstance;
extern BSUtilityShader* BSUtilityShader_pInstance;
// The fade node of the land LOD.
extern BSFadeNode* BSFadeNode_spNullFadeNode;
extern bool BSShaderManager_St_bInterior;
extern bool BSShaderManager_St_bLiteBrite;
extern bool bSimpleLightingMode_uValue_str;
// Shader LOD levels where the specular and the decal fade start and end.
extern float BSLightingShaderProperty_fSpecularLODFadeStart;
extern float BSLightingShaderProperty_fSpecularLODFadeEnd;
extern float BSLightingShaderProperty_fDecalLODFadeStart;
extern float BSLightingShaderProperty_fDecalLODFadeEnd;

class BSLightingShaderProperty : public BSShaderProperty {
public:
    void GetRenderPasses_Forward(BSGeometry* apGeom, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator);

    float kProjectedUVParams[4];
    float kProjectedUVColor[4];
    RenderPassArray kDepthMapRenderPassListA[3];
    BSRenderPass* pDepthRenderPass;
    RenderPassArray kForwardPassList;
    NiColor* pEmitColor;
    void* rootName;
    float fEmitColorScale;
    float fForcedDarkness;
    float fSpecularLODFade;
    float fEnvmapLODFade;
    unsigned int uiBaseTechniqueID;
    unsigned int ClearCommandBufferCount;
    unsigned short usDebugTintIndex;
    unsigned short uiStencilRef;
};

// src: PC_PDB_2019 0x1427ce4e0
void BSLightingShaderProperty::GetRenderPasses_Forward(BSGeometry* apGeom, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator)
{
    MemoryContextScope kMemoryContext(0x1c);
    if (auiRenderMode == 0x17)
        return;
    unsigned __int64 ulLocalFlags = ulFlags;
    if ((ulLocalFlags & (FlagMask(BSSP_TEMP_REFRACTION) | FlagMask(BSSP_REFRACTION))))
        return;

    unsigned int uiLODChanged = 0;
    unsigned char ucLODMode = 3;
    float fFade = 1.0f;
    if (!apAccumulator->b1stPerson) {
        fFade = pFadeNode->fCurrentFade;
        if (apGeom->GetFlag(12)) {
            uiLODChanged = pFadeNode->GetFlag(31);
            ucLODMode = pFadeNode->ucCurrentMeshLODLevel;
        }
        float fCurrentLOD = pFadeNode->fCurrentShaderLODLevel;
        float fPreviousLOD = pFadeNode->fPreviousShaderLODLevel;
        if ((ulLocalFlags & FlagMask(BSSP_SPECULAR)) &&
            !ProcessFadingLODFeature(fCurrentLOD, fPreviousLOD, BSLightingShaderProperty_fSpecularLODFadeStart, BSLightingShaderProperty_fSpecularLODFadeEnd, fSpecularLODFade, iLastRenderPassState))
            ulLocalFlags &= ~FlagMask(BSSP_SPECULAR);
        if (((ulLocalFlags & (FlagMask(BSSP_DECAL) | FlagMask(BSSP_DYNAMIC_DECAL)))) && !(ulLocalFlags & FlagMask(BSSP_NO_FADE))) {
            if (pFadeNode == BSFadeNode_spNullFadeNode) {
                float fDistance = (apGeom->m_kWorldBound.m_kCenter - apAccumulator->m_pkCamera->m_kWorld.m_Translate).Length() -
                                  apGeom->m_kWorldBound.m_fRadius;
                fDistance *= 1.0f / 30000.0f;
                if (fDistance > 1.0f)
                    fDistance = 1.0f;
                else if (fDistance < 0.0f)
                    fDistance = 0.0f;
                float fdecalFade = 1.0f;
                if (!ProcessFadingLODFeature(fDistance, BSLightingShaderProperty_fDecalLODFadeStart, BSLightingShaderProperty_fDecalLODFadeEnd, fdecalFade))
                    fFade = 0.0f;
                else
                    fFade *= fdecalFade;
            } else {
                float fdecalFade;
                if (!ProcessFadingLODFeature(fCurrentLOD, fPreviousLOD, BSLightingShaderProperty_fDecalLODFadeStart, BSLightingShaderProperty_fDecalLODFadeEnd, fdecalFade, iLastRenderPassState))
                    fFade = 0.0f;
                else
                    fFade *= fdecalFade;
            }
        }
    }

    float fNewAlpha = fFade * pMaterial->fMaterialAlpha;
    bool bNewTransparent = fNewAlpha < 1.0f;
    iLastRenderPassState = (bNewTransparent ^ (fAlpha < 1.0f)) ? 0x7fffffff : iLastRenderPassState;
    fAlpha = fNewAlpha;

    unsigned int uiShadowAccumFlags = GetLightData() ? GetLightData()->uiShadowAccumFlags : 0;
    unsigned int uiPassFlags = GetLightData() ? GetLightData()->uiShadowAccumFlags : 0;
    int iPassState = MakePassState(uiPassFlags, auiRenderMode);
    unsigned int uiLightListChanged = GetLightData() ? GetLightData()->uiLightListChanged >= uiLastAccumTime : 0;
    if ((iLastRenderPassState ^ iPassState) | uiLightListChanged | uiShadowAccumFlags | uiLODChanged) {
        RenderPassArray* pForwardPasses = &kForwardPassList;
        bool bDraw = !(TestFlag(ulLocalFlags, BSSP_LOCALMAP_HIDE_SECRET) && !BSShaderManager_St_bLiteBrite);
        if (fNewAlpha == 0.0f || !bDraw) {
            pForwardPasses->Clear();
            return;
        }

        NiAlphaProperty* pAlpha = apGeom->GetAlphaProperty();
        bool bOneBlend = pAlpha && (pAlpha->GetSrcBlendMode() == 0 || pAlpha->GetDestBlendMode() == 0);
        if (((ulLocalFlags & (FlagMask(BSSP_DECAL) | FlagMask(BSSP_DYNAMIC_DECAL)))) &&
            (!bOneBlend || (ulLocalFlags & FlagMask(BSSP_WEAPON_BLOOD))) && ((pAlpha && pAlpha->GetAlphaBlending()) || fNewAlpha < 1.0f)) {
            pForwardPasses->Clear();
            return;
        }

        bool bAlpha = bNewTransparent || (pAlpha && pAlpha->GetAlphaBlending());
        bool bShadowDir = !BSShaderManager_St_bInterior && auiRenderMode == 0x18;
        bool bDepthPass = false;

        BSRenderPass* pPass = pForwardPasses->Replace(pForwardPasses->pPassList, BSLightingShader_pInstance, this, apGeom, 0);
        BSRenderPass* pNext = pPass->pNext;
        pPass->ucLODMode = ucLODMode;

        BSLight* pplights[16];
        unsigned int uiNumLights = 0;
        if (GetLightData())
            uiNumLights = GetLightData()->CreateActiveLightList(pplights, 16, apAccumulator->pActiveShadowSceneNode, bShadowDir);
        pPass->SetLights(static_cast<unsigned char>(uiNumLights), pplights);

        if (bAlpha) {
            pPass->eAccumulationHint = 1;
            if (fFade < 1.0f) {
                if ((ulLocalFlags & FlagMask(BSSP_SCREENDOOR_ALPHA_FADE))) {
                    pPass->eAccumulationHint = 10;
                } else {
                    pPass->eAccumulationHint = 9;
                    bDepthPass = !(pAlpha && pAlpha->GetAlphaBlending());
                }
            }
        } else if ((ulLocalFlags & (FlagMask(BSSP_LOD_LANDSCAPE) | FlagMask(BSSP_LOD_OBJECTS)))) {
            pPass->eAccumulationHint = (ulLocalFlags & FlagMask(BSSP_LOD_LANDSCAPE)) ? 7 : 8;
        } else {
            pPass->eAccumulationHint = (ulLocalFlags & FlagMask(BSSP_TREE_ANIM)) ? 11 : 17;
        }

        unsigned int uiTechnique = 0;
        if ((ulLocalFlags & FlagMask(BSSP_VERTEX_COLORS)))
            uiTechnique = 1;
        if ((ulLocalFlags & FlagMask(BSSP_SKINNED)))
            uiTechnique |= 2;
        if ((ulLocalFlags & FlagMask(BSSP_MODEL_SPACE_NORMALS)))
            uiTechnique |= 4;
        if ((ulLocalFlags & FlagMask(BSSP_PROJECTED_UV)))
            uiTechnique |= 8;
        if ((ulLocalFlags & FlagMask(BSSP_ANISOTROPIC_LIGHTING)))
            uiTechnique |= 0x10;
        if ((ulLocalFlags & FlagMask(BSSP_PIPBOY_SCREEN)))
            uiTechnique |= 0x20;
        if ((ulLocalFlags & FlagMask(BSSP_MENU_SCREEN)))
            uiTechnique |= 0x80;
        if ((ulLocalFlags & FlagMask(BSSP_GREYSCALE_TO_PALETTE_COLOR)) && !(ulLocalFlags & FlagMask(BSSP_FACE)) &&
            !(ulLocalFlags & FlagMask(BSSP_SKIN_TINT)))
            uiTechnique |= 0x40;
        unsigned int uiLightingType = 0;
        if (!bSimpleLightingMode_uValue_str) {
            if ((ulLocalFlags & FlagMask(BSSP_ENVIRONMENT_MAPPING)))
                uiLightingType = 1;
            if ((ulLocalFlags & FlagMask(BSSP_GLOW_MAP)))
                uiLightingType = 2;
            if ((ulLocalFlags & FlagMask(BSSP_FACE)))
                uiLightingType = 4;
            if ((ulLocalFlags & FlagMask(BSSP_SKIN_TINT)))
                uiLightingType = 5;
            if ((ulLocalFlags & FlagMask(BSSP_HAIR)))
                uiLightingType = 6;
            if ((ulLocalFlags & FlagMask(BSSP_LANDSCAPE)))
                uiLightingType = 8;
            if ((ulLocalFlags & FlagMask(BSSP_NO_LOD_LAND_BLEND)))
                uiLightingType = 19;
            if ((ulLocalFlags & FlagMask(BSSP_LOD_LANDSCAPE)))
                uiLightingType = 18;
            if ((ulLocalFlags & FlagMask(BSSP_LOD_OBJECTS)))
                uiLightingType = 13;
            if ((ulLocalFlags & FlagMask(BSSP_MULTI_LAYER_PARALLAX)))
                uiLightingType = 11;
            if ((ulLocalFlags & FlagMask(BSSP_TREE_ANIM)))
                uiLightingType = 12;
            if ((ulLocalFlags & FlagMask(BSSP_PROJECTED_UV)))
                uiLightingType = 14;
            if ((ulLocalFlags & FlagMask(BSSP_EYE_ENVIRONMENT_MAPPING)))
                uiLightingType = 16;
        }
        pPass->ucExtraParam = 0;
        pPass->uiPassEnum = (uiLightingType << 8) | uiTechnique;

        if (apGeom->GetFlag(12) && pFadeNode->cMeshLODFadingLevel != 2) {
            unsigned char ucFadeLODMode = pFadeNode->ucCurrentMeshLODLevel | 0x80;
            for (BSRenderPass* pCurrent = pForwardPasses->pPassList; pCurrent; pCurrent = pCurrent->pNext) {
                if (pCurrent->eAccumulationHint == 10 || pCurrent->pShader != BSLightingShader_pInstance)
                    break;
                pPass = pForwardPasses->Replace(pNext, BSLightingShader_pInstance, this, pCurrent->pGeometry, pCurrent->uiPassEnum);
                pNext = pPass->pNext;
                pPass->SetLights(pCurrent->ucNumLights, pCurrent->ppSceneLights);
                pPass->ucExtraParam = pCurrent->ucExtraParam;
                pPass->eAccumulationHint = 10;
                pPass->ucLODMode = ucFadeLODMode;
            }
        }

        if (bDepthPass) {
            unsigned int uiDepthTechnique = DetermineUtilityShaderDecl() | 0x2000;
            if (pAlpha && pAlpha->GetAlphaTesting())
                uiDepthTechnique |= 0x80;
            pPass = pForwardPasses->Replace(pNext, BSUtilityShader_pInstance, this, apGeom, uiDepthTechnique);
            pPass->SetLights(0, 0);
            pPass->eAccumulationHint = 5;
            if (pPass->pCommandBuffer) {
                BSGraphics_gRenderer.CleanupCommandBuffer(pPass->pCommandBuffer);
                operator_delete_array(pPass->pCommandBuffer);
            }
            pPass->pCommandBuffer = static_cast<char*>(BSUtilityShader_pInstance->CreateCommandBuffer(pPass));
            pPass->eAccumulationHint = 16;
            pNext = pPass->pNext;
        }

        BSEffectShaderData* pEffect = pEffectData;
        // Q14: the trim of the list is written in both arms of the effect-data test. The two calls merge after
        // register allocation, but the extra use of the pass list gives it the original's register (r15) with its
        // address formed before the draw test; with one shared call the registers rotate or the lea sinks.
        if (pEffect) {
            if (!(ulLocalFlags & FlagMask(BSSP_EYE_ENVIRONMENT_MAPPING))) {
                unsigned int uiEffectTechnique = 0x204;
                if (ulLocalFlags & FlagMask(BSSP_VERTEX_COLORS))
                    uiEffectTechnique = 0x205;
                if ((ulLocalFlags & FlagMask(BSSP_SKINNED)))
                    uiEffectTechnique |= 2;
                if (!(ulLocalFlags & FlagMask(BSSP_MODEL_SPACE_NORMALS)))
                    uiEffectTechnique |= 0x800000;
                if (pEffect->bFalloff)
                    uiEffectTechnique |= 0x2000;
                if (pEffect->bFalloffColor)
                    uiEffectTechnique |= 0x4000;
                if (pEffect->bGrayscaleToPaletteAlpha)
                    uiEffectTechnique |= 0x8000;
                if (pEffect->bSoft)
                    uiEffectTechnique |= 0x800;
                if (!pEffect->bNoAlphaTest && pAlpha && pAlpha->GetAlphaTesting())
                    uiEffectTechnique |= 0x20000;
                if (pEffect->bGrayscaleToPaletteColor)
                    uiEffectTechnique |= 0x400;
                if (pEffect->uiBlendMode == 0)
                    uiEffectTechnique |= 0x20;
                pPass = pForwardPasses->Replace(pNext, BSEffectShader_pInstance, this, apGeom, uiEffectTechnique);
                pNext = pPass->pNext;
                pPass->eAccumulationHint = fFade < 1.0f ? 1 : 3;
                pPass->SetLights(0, 0);
                if (pEffect->spEnvironmentTexture) {
                    for (BSRenderPass* pCurrent = pForwardPasses->pPassList; pCurrent; pCurrent = pCurrent->pNext) {
                        switch (pCurrent->eAccumulationHint) {
                        case 0:
                        case 3:
                        case 17:
                            pCurrent->eAccumulationHint = 18;
                            break;
                        }
                    }
                    unsigned int uiMaskTechnique = 0x102082;
                    if (ulLocalFlags & FlagMask(BSSP_VERTEX_COLORS))
                        uiMaskTechnique = 0x102083;
                    if ((ulLocalFlags & FlagMask(BSSP_SKINNED)))
                        uiMaskTechnique |= 4;
                    if (!(ulLocalFlags & FlagMask(BSSP_MODEL_SPACE_NORMALS)))
                        uiMaskTechnique |= 0x18;
                    pPass = pForwardPasses->Replace(pNext, BSUtilityShader_pInstance, this, apGeom, uiMaskTechnique);
                    pPass->eAccumulationHint = 16;
                    pPass->SetLights(0, 0);
                    if (pPass->pCommandBuffer) {
                        BSGraphics_gRenderer.CleanupCommandBuffer(pPass->pCommandBuffer);
                        operator_delete_array(pPass->pCommandBuffer);
                    }
                    pPass->pCommandBuffer = static_cast<char*>(BSUtilityShader_pInstance->CreateCommandBuffer(pPass));
                }
            }
            pForwardPasses->ClearAfter(pPass);
        } else {
            pForwardPasses->ClearAfter(pPass);
        }
        iLastRenderPassState = MakePassState(GetLightData() ? GetLightData()->uiShadowAccumFlags : 0, auiRenderMode);
    }
}
}   // namespace ns_BSLightingShaderProperty_GetRenderPasses_Forward
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
