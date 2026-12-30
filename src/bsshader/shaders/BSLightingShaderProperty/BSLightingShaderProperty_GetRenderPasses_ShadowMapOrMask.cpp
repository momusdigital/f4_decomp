#include "f4_common.h"
#include "Setting.h"
#include "shared/BSShader.h"
#include "types/BSLight.h"
#include "types/BSShaderPropertyLightData.h"
#include "types/BSUtilityShader.h"

// Files this thread's allocations under one memory context for the scope and restores it on exit.
struct MemoryContextScope
{
    uint32_t uiPrevious;
    MemoryContextScope(uint32_t auiContext)
    {
        uiPrevious = etMemContextS;
        etMemContextS = auiContext;
    }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

void operator delete[](void* pMemory);

extern void* BSShaderManager_St_spClipVolumeGeom_m_pObject; // shadow-pass gate global

class BSGeometry;
class BSRenderPass;
class BSShaderAccumulator;
class BSMergeInstancedTriShape;

// src: PC_PDB_2019 class BSShaderMaterial (graphics fade factor at 0x80)
class BSShaderMaterial
{
public:
    char pad_0000[0x80];
    float fLODFade; // 0x80
};


// src: PC_PDB_2019 class BSFadeNode (light data at 0x140, current fade at 0x1a0)
class BSFadeNode
{
public:
    char pad_0000[0x11e];
    uint8_t ucRTTIFadeType; // 0x11e
    char pad_011f[0x21];
    BSShaderPropertyLightData kLightData; // 0x140
    char pad_0168[0x38];
    float fCurrentFade; // 0x1a0
};

// src: PC_PDB_2019 class BSEffectShaderData (pointer read at 0x20)
class NiTexture;
class BSEffectShaderData
{
public:
    char pad_0000[0x20];
    NiTexture* pPaletteTexture; // 0x20
};

// src: PC_PDB_2019 class BSShaderProperty field offsets and virtual slots used here, with nested RenderPassArray
class BSShaderProperty
{
public:
    class RenderPassArray
    {
    public:
        BSRenderPass* pPassList; // 0x0

        // src: PC_PDB_2019 BSShaderProperty::RenderPassArray::Add params
        BSRenderPass* Add(BSShader* apShader, BSShaderProperty* apShaderProperty, BSGeometry* apGeometry, uint32_t auiPassEnum,
            unsigned char aucNumLights, BSLight* apSceneLight, BSLight* apSceneLight1, BSLight* apSceneLight2, BSLight* apSceneLight3);
    };

    virtual void Unk00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void Unk03(); virtual void Unk04();
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip();
    virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void Type(); virtual void Update(); virtual void SetupGeometry(); virtual void GetRenderPasses();
    virtual RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry* apGeom, uint32_t auiRenderMode, BSShaderAccumulator* apAccumulator); // slot 44 (+0x160)
    virtual void GetRenderPasses_LocalMap(); virtual void CreateVatsMaskRenderPass(); virtual void GetNumberofPasses(); virtual void GetRenderDepthPass(); virtual void CanMerge();
    virtual void SetMaterialAlpha(); virtual void QMaterialAlpha(); virtual void GetRootName(); virtual void ForEachTexture(); virtual void QShader();
    virtual void ClearUnusedMaterialValues(); virtual void ClarifyShader(); virtual void GetBaseTexture(); virtual void GetWaterFogPassList(); virtual void AcceptsEffectData();
    virtual void PrecacheTextures();
    virtual uint32_t DetermineUtilityShaderDecl() const; // slot 61 (+0x1e8)

    char pad_0008[0x20];                    // NiShadeProperty body
    float fAlpha;                          // 0x28
    int iLastRenderPassState;              // 0x2c
    uint64_t ulFlags;                      // 0x30
    RenderPassArray kRenderPassList;       // 0x38
    RenderPassArray kDebugRenderPassList;  // 0x40
    BSFadeNode* pFadeNode;                 // 0x48
    BSEffectShaderData* pEffectData;       // 0x50
    BSShaderMaterial* pMaterial;           // 0x58
};

// src: PC_PDB_2019 class BSLightingShaderProperty field offsets used here
class BSLightingShaderProperty : public BSShaderProperty
{
public:
    virtual RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry* apGeom, uint32_t auiRenderMode, BSShaderAccumulator* apAccumulator);

    char pad_0060[0x30];                            // 0x60..0x90
    RenderPassArray kDepthMapRenderPassListA[3];    // 0x90
    BSRenderPass* pDepthRenderPass;                 // 0xa8
    RenderPassArray kForwardPassList;               // 0xb0
};

// src: PC_PDB_2019 class BSRenderPass offsets used here
class BSRenderPass
{
public:
    char* pCommandBuffer;      // 0x00
    char pad_0008[0x40];        // 0x08..0x48
    uint32_t uiPassEnum;       // 0x48
    uint8_t ucPassType;        // 0x4c
    char pad_004d[1];
    uint8_t ucShadowLightIndex; // 0x4e
};

// src: PC_PDB_2019 class NiAlphaProperty (m_uFlags at 0x28: bit 0 alpha blend, bit 9 alpha test)
class NiAlphaProperty
{
public:
    char pad_0000[0x28];
    uint16_t usFlags; // 0x28
};

// src: PC_PDB_2019 class BSGeometry offsets and virtual slots used here
// (NiAVObject::m_uFlags at 0x108, spProperties[0] at 0x130, ucType at 0x158, IsBSMergeInstancedTriShape slot 63 at +0x1f8)
class BSGeometry
{
public:
    virtual void Unk00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void Unk03(); virtual void Unk04();
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip();
    virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(); virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound(); virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms();
    virtual void PreAttachUpdate(); virtual void PostAttachUpdate(); virtual void OnVisible(); virtual void UpdatePropertyControllers(); virtual void GetSegmentData();
    virtual void SetSegmentData(); virtual void GetCustomIndexBuffer(); virtual void IsBSCombinedTriShape();
    virtual BSMergeInstancedTriShape* IsBSMergeInstancedTriShape(); // slot 63 (+0x1f8)

    char pad_0008[0x100];          // 0x08..0x108
    union
    {
        uint64_t ulGeomFlags;      // 0x108
        struct
        {
            uint64_t ulLowBits : 12;
            uint64_t bFixedBound : 1; // bit 12 (0x1000)
        } kFlagBits;
    };
    char pad_0110[0x20];           // 0x110..0x130
    NiAlphaProperty* pAlphaProp;   // 0x130 (spProperties[0])
    char pad_0138[0x20];           // 0x138..0x158
    uint8_t ucType;                // 0x158
};

// src: PC_PDB_2019 class BSShaderAccumulator offsets used here
class BSShaderAccumulator
{
public:
    char pad_0000[0xb0];
    bool b1stPerson;             // 0xb0
    char pad_00b1[0x4cf];         // 0xb1..0x580
    uint32_t uiDepthPassIndex;   // 0x580
};

namespace BSGraphics
{
    struct Renderer
    {
        void CleanupCommandBuffer(char* pCmd);
    };
}
extern BSGraphics::Renderer BSGraphics_gRenderer; // ?gRenderer@BSGraphics@@3VRenderer@1@A


extern BSUtilityShader* BSUtilityShader_pInstance;

// src: PC_PDB_2019 BSLightingShaderProperty::GetRenderPasses_ShadowMapOrMask
BSShaderProperty::RenderPassArray* BSLightingShaderProperty::GetRenderPasses_ShadowMapOrMask(BSGeometry* apGeom, uint32_t auiRenderMode,
    BSShaderAccumulator* apAccumulator)
{
    MemoryContextScope kMemoryContextScope(0x1c);

    bool bFixedBound = apGeom->kFlagBits.bFixedBound;
    uint8_t ucShadowLight = 3;
    if (bFixedBound)
        ucShadowLight = this->pFadeNode->ucRTTIFadeType;
    BSShaderMaterial* pMaterial = this->pMaterial;
    BSFadeNode* pFadeNode = this->pFadeNode;
    NiAlphaProperty* pAlphaProp = apGeom->pAlphaProp;
    if (!(pMaterial->fLODFade * pFadeNode->fCurrentFade >= 1.0f))
    {
        return nullptr;
    }
    uint64_t ulFlags = this->ulFlags;
    if (ulFlags & 0xc008004ULL)
    {
        return nullptr;
    }
    if (pAlphaProp && (pAlphaProp->usFlags & 1))
    {
        return nullptr;
    }
    if (((ulFlags >> 9) & 1ULL) == 0 && ((ulFlags & 0x400000000ULL) == 0 || auiRenderMode != 0x10))
    {
        if (auiRenderMode != 0xd)
        {
            return nullptr;
        }
    }
    if (auiRenderMode == 0xd)
    {
        BSShaderPropertyLightData* pLightData = this->pFadeNode ? &this->pFadeNode->kLightData : nullptr;
        if (!((pLightData && pLightData->uiShadowAccumFlags > 0) || apAccumulator->b1stPerson))
        {
            return nullptr;
        }
    }

    uint32_t uiLightIndex = apAccumulator->uiDepthPassIndex;
    BSRenderPass* pPass = kDepthMapRenderPassListA[uiLightIndex].pPassList;
    if (pPass)
    {
        uint32_t uiPassEnum = pPass->uiPassEnum;
        pPass->ucShadowLightIndex = ucShadowLight;
        uiPassEnum &= 0xfffe1fff;
        if (auiRenderMode == 0xd)
        {
            uiPassEnum |= 0x2000;
        }
        else
        {
            uiPassEnum |= 0x4000;
            if (auiRenderMode == 0xe || auiRenderMode == 0x10)
                uiPassEnum |= 0x8000;
            else if (auiRenderMode == 0x11)
                uiPassEnum |= 0x10000;
            if ((this->ulFlags & 0x400000000ULL) && BSShaderManager_St_spClipVolumeGeom_m_pObject)
                uiPassEnum |= 0x100;
            if (this->pEffectData && this->pEffectData->pPaletteTexture)
            {
                uiPassEnum |= 0x10000000;
                if (pPass->pCommandBuffer)
                {
                    BSGraphics_gRenderer.CleanupCommandBuffer(pPass->pCommandBuffer);
                    delete[] pPass->pCommandBuffer;
                }
                pPass->pCommandBuffer = nullptr;
            }
        }
        if (this->ulFlags & 0x10000000000000ULL)
            pPass->ucPassType = 0x15;
        pPass->uiPassEnum = uiPassEnum;
    }
    else
    {
        uint32_t uiPassEnum;
        if (uiLightIndex != 0 && kDepthMapRenderPassListA[0].pPassList)
        {
            uiPassEnum = kDepthMapRenderPassListA[0].pPassList->uiPassEnum & 0xfffe7fff;
        }
        else
        {
            uiPassEnum = DetermineUtilityShaderDecl();
            if (apGeom->ucType == 0xf)
            {
                uiPassEnum |= 0x200040;
                if ((this->ulFlags & 0x200000000000000ULL) > 0)
                    uiPassEnum |= 0x80;
            }
            else if (apGeom->IsBSMergeInstancedTriShape())
            {
                uiPassEnum |= 0xa00000;
            }
            uiPassEnum |= (auiRenderMode == 0xd) ? 0x2000 : 0x4000;
            NiAlphaProperty* pGeomAlphaProp = apGeom->pAlphaProp;
            if (pGeomAlphaProp)
            {
                uint16_t usAlphaFlags = pGeomAlphaProp->usFlags;
                unsigned char ucShifted = (unsigned char)(usAlphaFlags >> 9);
                if (ucShifted & 1)
                    uiPassEnum |= 0x80;
            }
        }
        if (uiPassEnum != 0)
        {
            if (auiRenderMode == 0x10)
                uiPassEnum |= 0x8000;
            else if (auiRenderMode == 0x11)
                uiPassEnum |= 0x10000;
            if (this->pEffectData && this->pEffectData->pPaletteTexture)
                uiPassEnum |= 0x10000000;
            BSRenderPass* pNewPass = kDepthMapRenderPassListA[uiLightIndex].Add(BSUtilityShader_pInstance, this, apGeom, uiPassEnum, 0, nullptr,
                nullptr, nullptr, nullptr);
            if (pNewPass->pCommandBuffer)
            {
                BSGraphics_gRenderer.CleanupCommandBuffer(pNewPass->pCommandBuffer);
                delete[] pNewPass->pCommandBuffer;
            }
            pNewPass->pCommandBuffer = (char*)BSUtilityShader_pInstance->CreateCommandBuffer(pNewPass);
            pNewPass->ucShadowLightIndex = ucShadowLight;
            if (this->ulFlags & 0x2000000000000000ULL)
                pNewPass->ucPassType = 0xb;
            else if (this->ulFlags & 0x10000000000000ULL)
                pNewPass->ucPassType = 0x15;
        }
    }
    return &kDepthMapRenderPassListA[uiLightIndex];
}
