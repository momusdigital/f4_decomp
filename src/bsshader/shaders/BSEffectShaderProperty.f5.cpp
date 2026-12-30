// Functions of bsshader/shaders/BSEffectShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <math.h>
#include "types/NiRTTI.h"
#include "types/NiParticles.h"
#include "types/BSLight.h"
#include "types/BSMergeInstancedTriShape.h"
#include "types/BSMultiIndexTriShape.h"
#include "shared/BSShader.h"
#include "types/ShadowSceneNode.h"
#include "types/BSEffectShaderData.h"
#include "shared/NiColor.h"

// @f4 0x1427cae10  bsshader/shaders/BSEffectShaderProperty.cpp:444
namespace ns_BSEffectShaderProperty_GetRenderPasses {
class NiAlphaProperty;
class BSGeometry;
class BSParticleShaderCubeEmitter;
class BSRenderPass;
class BSShaderAccumulator;
class BSShaderProperty;

// The per-thread memory context of the allocator.
extern __declspec(thread) unsigned int etMemContextS;

// Tags allocations made in its scope.
struct MemoryContextScope {
    unsigned int uiPrevious;
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

class NiTexture : public NiRefObject {
public:
    unsigned short GetMinLOD() const;
};

class NiAlphaProperty {
public:
    bool GetAlphaBlending() const { return (m_uFlags & 1) != 0; }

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

class BSFadeNode {
public:
    bool GetFlag(unsigned int auiBit) const { return ((m_uFlags >> auiBit) & 1) != 0; }

    unsigned char nodeData[0x108];
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
    unsigned char fadeData[0x140 - 0x120];
    BSShaderPropertyLightData kLightData;
    unsigned char lightList[0x1a0 - 0x14c];
    float fCurrentFade;
};

class BSShaderMaterial {
public:
    unsigned char materialData[0x58];
    NiTexture* spBaseTexture;
};

class BSParticleShaderCubeEmitter {
public:
    unsigned char emitterData[0xf60];
    float fDensity;
};

class BSGeometry : public NiRefObject {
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
    virtual BSMultiIndexTriShape* IsMultiIndexTriShape();

    bool GetFlag(unsigned int auiBit) const { return ((m_uFlags >> auiBit) & 1) != 0; }
    NiAlphaProperty* GetAlphaProperty() const { return spProperties[0]; }

    unsigned char objectData[0x108 - 0x10];
    unsigned __int64 m_uFlags;
    unsigned char fadeData[0x130 - 0x110];
    NiAlphaProperty* spProperties[2];
};

class BSRenderPass {
public:
    BSRenderPass(BSShader* apShader, BSShaderProperty* apShaderProperty, BSGeometry* apGeometry, unsigned int auiPassEnum,
                 unsigned char aucNumLights, BSLight** appSceneLights);
    static void* operator new(unsigned __int64 size);
    void SetLights(unsigned char aucNumLights, BSLight** appSceneLights);
    void SetNext(BSRenderPass* apPass);

    void* pCommandBuffer;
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
    unsigned char accumulatorData[0xb0];
    bool b1stPerson;
    unsigned char batchData[0x558 - 0xb1];
    ShadowSceneNode* pActiveShadowSceneNode;
};

class BSShaderProperty : public NiRefObject {
public:
    class RenderPassArray {
    public:
        void Clear();
        BSRenderPass* Add(BSShader* apShader, BSShaderProperty* apShaderProperty, BSGeometry* apGeometry, unsigned int auiPassEnum,
                          unsigned char aucNumLights, BSLight* apSceneLight, BSLight* apSceneLight1, BSLight* apSceneLight2,
                          BSLight* apSceneLight3);

        BSRenderPass* pPassList;
    };
    // src: modding community (the NIF shader flag names, by bit)
    enum EShaderPropertyFlag {
        BSSP_SKINNED = 1,
        BSSP_TEMP_REFRACTION = 2,
        BSSP_UI_MASK_RECTS = 11,
        BSSP_NON_PROJECTIVE_SHADOWS = 13,
        BSSP_REFRACTION = 15,
        BSSP_FIRE_REFRACTION = 16,
        BSSP_DECAL = 26,
        BSSP_DYNAMIC_DECAL = 27,
        BSSP_TINT = 41,
        BSSP_GRASS_BILLBOARD = 45,
        BSSP_PIPBOY_SCREEN = 60,
        BSSP_EFFECT_LIGHTING = 62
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

    bool GetFlag(EShaderPropertyFlag aeFlag) const { return (ulFlags & (1ui64 << aeFlag)) > 0; }
    BSShaderPropertyLightData* GetLightData() { return pFadeNode ? &pFadeNode->kLightData : 0; }

protected:
    void SetAlpha(float afAlpha);

public:
    unsigned char propertyData[0x28 - 0x10];
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    unsigned int ClearRenderPassesLock;
};

// The effect shader and the utility shader.
extern BSShader* BSEffectShader_pInstance;
extern BSShader* BSUtilityShader_pInstance;
// Deferred effect lighting is enabled.
extern bool BSEffectShaderProperty_bLightingEnabled;
// A mesh LOD level forced for every object, or 0xff.
extern unsigned char BSShaderManager_ucCurrentMeshLODLevel;
extern bool BSShaderManager_St_ForceEffectShaderPremultAlpha;

class BSEffectShaderProperty : public BSShaderProperty {
public:
    virtual RenderPassArray* GetRenderPasses(BSGeometry* apGeom, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator);
    unsigned int DetermineTechniqueID(BSGeometry* apGeom, NiAlphaProperty* apAlpha) const;

    BSParticleShaderCubeEmitter* pEnvCubeEmitter;
    const NiColor* pExternalEmitColor;
    unsigned int uiBaseTextureIndex;
};

// src: PC_PDB_2019 0x1427cae10
BSShaderProperty::RenderPassArray* BSEffectShaderProperty::GetRenderPasses(BSGeometry* apGeom, unsigned int auiRenderMode,
                                                                          BSShaderAccumulator* apAccumulator)
{
    MemoryContextScope kMemoryContext(0x1c);
    if (auiRenderMode >= 13 && auiRenderMode <= 17)
        return 0;

    BSMergeInstancedTriShape* pMergeInstanced = apGeom->IsBSMergeInstancedTriShape();
    bool bLODChanged = false;
    unsigned char ucLODMode = 3;
    if (apGeom->GetFlag(12)) {
        ucLODMode = BSShaderManager_ucCurrentMeshLODLevel;
        if (ucLODMode == 0xff) {
            ucLODMode = pFadeNode->ucCurrentMeshLODLevel;
            bLODChanged = pFadeNode->GetFlag(31);
        } else {
            bLODChanged = true;
        }
    }

    if (apAccumulator->b1stPerson)
        SetAlpha(QMaterialAlpha());
    else {
        float fFade = pFadeNode->fCurrentFade;
        SetAlpha(fFade * QMaterialAlpha());
    }

    bool bEffectLighting = BSEffectShaderProperty_bLightingEnabled;
    if ((GetFlag(BSSP_EFFECT_LIGHTING) && bEffectLighting && GetLightData() &&
         GetLightData()->uiLightListChanged >= uiLastAccumTime) ||
        iLastRenderPassState == 0x7fffffff || bLODChanged || iLastRenderPassState != (bEffectLighting ? 1 : 2)) {
        kRenderPassList.Clear();
        if (GetFlag(BSSP_TEMP_REFRACTION) && !GetFlag(BSSP_PIPBOY_SCREEN))
            return &kRenderPassList;
        if (pMaterial->spBaseTexture && pMaterial->spBaseTexture->GetMinLOD() > 2)
            return &kRenderPassList;

        if (GetFlag(BSSP_REFRACTION)) {
            unsigned int uiTechnique = GetFlag(BSSP_SKINNED) ? 0x1e : 0x1a;
            uiTechnique |= 0x200;
            if (GetFlag(BSSP_FIRE_REFRACTION))
                uiTechnique |= 0x400;
            if (GetFlag(BSSP_NON_PROJECTIVE_SHADOWS))
                uiTechnique |= 0x800;
            if (pMergeInstanced)
                uiTechnique |= 0xa00000;
            BSRenderPass* pPass = kRenderPassList.Add(BSUtilityShader_pInstance, this, apGeom, uiTechnique, 0, 0, 0, 0, 0);
            pPass->SetLights(0, 0);
            pPass->eAccumulationHint = 5;
            return &kRenderPassList;
        }

        NiAlphaProperty* pAlpha = apGeom->GetAlphaProperty();
        unsigned int uiTechnique = DetermineTechniqueID(apGeom, pAlpha);
        if (pMergeInstanced)
            uiTechnique |= 0x20000000;
        if (apAccumulator->b1stPerson)
            uiTechnique &= ~0x1000;
        if (GetFlag(BSSP_UI_MASK_RECTS))
            uiTechnique |= 0x8000000;
        if (BSShaderManager_St_ForceEffectShaderPremultAlpha)
            uiTechnique |= 0x40000000;
        if (GetFlag(BSSP_DECAL) || GetFlag(BSSP_DYNAMIC_DECAL))
            uiTechnique |= 0x10000000;

        BSRenderPass* pPass = kRenderPassList.Add(BSEffectShader_pInstance, this, apGeom, uiTechnique, 0, 0, 0, 0, 0);
        pPass->ucLODMode = ucLODMode;
        if (GetFlag(BSSP_DECAL) || GetFlag(BSSP_DYNAMIC_DECAL)) {
            if (pAlpha && pAlpha->GetAlphaBlending())
                pPass->eAccumulationHint = 3;
            else
                pPass->eAccumulationHint = 2;
        } else if (GetFlag(BSSP_GRASS_BILLBOARD)) {
            pPass->eAccumulationHint = 0x14;
        } else if (fAlpha < 1.0f || (pAlpha && pAlpha->GetAlphaBlending()) || apGeom->IsParticlesGeom() || (uiTechnique & 0x10) ||
                   (uiTechnique & 0x200000)) {
            pPass->eAccumulationHint = 1;
        }

        if (uiTechnique & 0x400) {
            BSLight* pplights[5];
            unsigned int uiLights = GetLightData()->CreateActiveLightList(pplights, BSEffectShaderProperty_bLightingEnabled ? 5 : 1,
                                                                          apAccumulator->pActiveShadowSceneNode, false);
            pPass->SetLights(static_cast<unsigned char>(uiLights), pplights);
        }

        if (apGeom->GetFlag(12) && pFadeNode->cMeshLODFadingLevel != 2) {
            BSRenderPass* pFirstFade = 0;
            BSRenderPass* pPrevFade = 0;
            BSRenderPass* pLast = 0;
            for (BSRenderPass* pCurrent = kRenderPassList.pPassList; pCurrent; pCurrent = pCurrent->pNext) {
                BSRenderPass* pFade = new BSRenderPass(BSEffectShader_pInstance, this, pCurrent->pGeometry, pCurrent->uiPassEnum, 0, 0);
                pFade->ucExtraParam = pCurrent->ucExtraParam;
                pFade->ucLODMode = pFadeNode->ucCurrentMeshLODLevel | 0x80;
                pFade->eAccumulationHint = 9;
                pFade->SetLights(pCurrent->ucNumLights, pCurrent->ppSceneLights);
                if (!pFirstFade)
                    pFirstFade = pFade;
                pLast = pCurrent;
                if (pPrevFade)
                    pPrevFade->SetNext(pFade);
                pPrevFade = pFade;
            }
            if (pLast)
                pLast->SetNext(pFirstFade);
        }

        if (GetFlag(BSSP_TINT)) {
            pPass = new BSRenderPass(BSUtilityShader_pInstance, this, pPass->pGeometry, 0x400000, 0, 0);
            pPass->eAccumulationHint = 1;
            pPass->ucLODMode = ucLODMode;
        }

        if (uiTechnique & 0x3000000) {
            pPass->eAccumulationHint = 1;
            pPass->ucExtraParam = 0;
            unsigned int uiPasses = static_cast<unsigned int>(ceilf(pEnvCubeEmitter->fDensity));
            for (unsigned int i = 1; i < uiPasses; ++i) {
                BSRenderPass* pExtra = kRenderPassList.Add(BSEffectShader_pInstance, this, apGeom, uiTechnique, 0, 0, 0, 0, 0);
                pExtra->ucExtraParam = static_cast<unsigned char>(i);
                pExtra->eAccumulationHint = 1;
                pExtra->SetLights(pPass->ucNumLights, pPass->ppSceneLights);
            }
        }

        iLastRenderPassState = BSEffectShaderProperty_bLightingEnabled ? 1 : 2;
    }
    return &kRenderPassList;
}
}   // namespace ns_BSEffectShaderProperty_GetRenderPasses
